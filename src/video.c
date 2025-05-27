#include "video.h"
#include "map.h"
#include <dos.h>
#include <i86.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

unsigned char frameBufferOnRam[64000+(32*200+32*200)]; // (32*200+32*200) are extra side buffer
unsigned char *backgroundMap;
unsigned char *dashboard;
unsigned char *fullMiniMapBitmapOnRam;
unsigned short currentMapPivot;
unsigned char scrollDirection;
long bytes_read;

void set_video_mode(short mode) {
  _asm {
        mov ax, mode
        int 10h
  }
}

void waitVBlank() {
  _asm {
        mov ax, 0601h
        mov bx, 0x3DA
        mov cx, 1
        mov dx, 1
        int 31h 
        jnc wait_for_vblank 
hang_forever:
        jp	hang_forever

wait_for_vblank:
        mov 	dx, 0x3DA
        in 		al, dx
        test 	al, 8
        jz 		wait_for_vblank
  }
}

void overwriteBufferWithAnotherBuffer(unsigned char *dest, unsigned char *src) {
  memcpy(dest, src, 64000);
}

void overwriteBufferWithAnotherBufferExt(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth) {
  unsigned char srcCurrentRow;

  for (srcCurrentRow=0;srcCurrentRow<srcRows;srcCurrentRow++){
    memcpy(dest, src, srcRowWidth);  
    dest+=destWidth;
    src+=srcRowWidth;
  }
}

void overwriteBufferWithAnotherBufferExtClipped(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow) {
  unsigned char srcCurrentRow;

  for (srcCurrentRow=0;srcCurrentRow<srcRows;srcCurrentRow++){
    memcpy(dest, src, amountSrcBytesPerRow);  
    dest+=destWidth;
    src+=srcRowWidth;
  }
}

void overwriteBufferWithAnotherBufferExtClippedReverse(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow) {
  unsigned char srcCurrentRow;

  src=src+(srcRowWidth*(srcRows-1));
  for (srcCurrentRow=srcRows;srcCurrentRow>0;srcCurrentRow--){
    reverse_memcpy(dest, src, amountSrcBytesPerRow);  
    dest+=destWidth;
    src-=srcRowWidth;
  }
}

void copy_rotated_map_portion_plus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height){
  int y,x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x=src_x+8;
  src_y=src_y+8;
  for (x = src_x + copy_width - 1; x >= src_x; x--) {
    for (y = src_y; y < src_y + copy_height;y++) {
          dest[dest_pixel_y * (320+64) + dest_pixel_x] = src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
          dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}


void copy_rotated_map_portion_minus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height){
  int y,x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x=src_x+8;
  src_y=src_y+8;
  for (x = src_x; x < src_x + copy_width; x++) {
    for (y = src_y + copy_height - 1; y >= src_y ;y--) {
          dest[dest_pixel_y * (320+64) + dest_pixel_x] = src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
          dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}



// Función para copiar n bytes desde src (en orden inverso) a dst (en orden ascendente)
void reverse_memcpy(void *dst, const void *src, unsigned short n) {
    unsigned short i;

    unsigned char *d = (unsigned char *)dst;           // Puntero al destino
    const unsigned char *s = (const unsigned char *)src; // Puntero al origen
    s += n - 1;                                       // Mover src al final

    for (i = 0; i < n; i++) {
        d[i] = s[-i]; // Copiar desde el final de src hacia atrás
    }
}


void paint4x4SquareAtMiniMapXY(unsigned char column, unsigned char row, unsigned char color){
  int x,y;
  
  unsigned char *ptr = frameBufferOnRam+32+(160 - 14)+(384*150) + row*4*384 + column*4;
  memset(ptr, color, 4);
  ptr=ptr+384;
  memset(ptr, color, 4);
  ptr=ptr+384;
  memset(ptr, color, 4);
  ptr=ptr+384;
  memset(ptr, color, 4);
}




void dumpBufferToVideo(unsigned char *src) {
  unsigned char dstCurrentRow;
  unsigned char *ptr = (char *)SCREEN_LIN_ADDR;

  for (dstCurrentRow=0;dstCurrentRow<200;dstCurrentRow++){
    memcpy(ptr, src, 320);  
    ptr+=320;
    src+=64+320;
  }

}

/*
void blitSpriteOnBuffer(unsigned char *dst, const unsigned char *sprite, int x,
                        int y, int width, int height) {
  int i;
  int indice_dst;
  int indice_spr;

  indice_spr = 0; //sprite primera fila
  for (i = 0; i < height; i++) {
    // Calcular la posición en dst para la fila actual
    //indice_dst = ((y + i) << 8) + ((y + i) << 6) + x; //
    indice_dst = ((y + i) << 8) + ((y + i) << 7) + x; //
    //  Copiar los bytes de la fila actual
    memcpy(&dst[indice_dst], &sprite[indice_spr], width);
    // Calcular la posición en sprite para la siguiente fila
    indice_spr = indice_spr + width;
  }
}
*/


void blitSpriteOnBuffer(unsigned char *dst, const unsigned char *sprite, int x,
                        int y, int width, int height) {

  _asm {

        pushad // Salvar todos los registros generales

        // Cargar parámetros desde la pila en registros
        mov esi, sprite // ESI = puntero al sprite (fuente)
        mov edi, dst // EDI = puntero al buffer destino
        mov ebx, y // EBX = coordenada y
        mov edx, x // EDX = coordenada x
        mov ecx, 0 // ECX = contador i (inicia en 0)

bucle_filas:
        cmp ecx, height // Comparar i con 16
        jge fin_bucle // Si i >= 16, salir del bucle

            // Calcular (y + i)
        mov eax, ebx // EAX = y
        add eax, ecx // EAX = y + i

        push  ebp

            // Calcular indice_dst = ((y + i) << 8) + ((y + i) << 7) + x (used to be ((y + i) << 8) + ((y + i) << 6))
        mov ebp, eax // EBP = y + i (temporal)
        shl ebp, 8 // EBP = (y + i) << 8
        mov eax, ebp // EAX = (y + i) << 8
        shr ebp, 1 // EBP = (y + i) << 7 (<<8 >>1 = <<7)
        add eax, ebp // EAX = (y + i) << 8 + (y + i) << 7
        add eax, edx // EAX = indice_dst = ... + x

        pop   ebp

            // Calcular indice_bola = i << 4
            // mov ebp, ecx // EBP = i
            // shl ebp, 4 // EBP = i << 4 (indice_bola)

            // Ajustar punteros para la copia
            // push esi // Guardar ESI original
        push edi               // Guardar EDI original
                                  // add esi, ebp // ESI = sprite + indice_bola
        add edi, eax // EDI = dst + indice_dst
       

        push ecx // Guardar ECX (i)
        mov ecx, width // ECX = 16 (bytes a copiar)		
inner_loop:
        cmp byte ptr [ds:esi], 0 // Comparar el byte en DS:ESI con 0
        jz es_cero // Si es cero, saltar a es_cero
        movsb // Copiar byte de DS:ESI a ES:EDI y aumentar ESI, EDI
        jmp inner_loop_end // Saltar al final
es_cero:
        inc esi // Incrementar ESI
        inc edi // Incrementar EDI
inner_loop_end:
    
        dec	ecx
        jnz	inner_loop
        pop ecx // Restaurar ECX (i)

            // Copiar 16 bytes
            // push ecx            // Guardar ECX (i)
            // mov ecx, 16         // ECX = 16 (bytes a copiar)
            // rep movsb           // Copiar 16 bytes de [ESI] a [EDI]
            // pop ecx             // Restaurar ECX (i)

            // Restaurar punteros originales
        pop edi // Restaurar EDI
                   // pop esi // Restaurar ESI

                // Incrementar i y continuar
        inc ecx // i++
        jmp bucle_filas // Volver al inicio del bucle

fin_bucle:
        popad // Restaurar todos los registros
  }
}

void setRGB(unsigned char index, unsigned char r, unsigned char g,
            unsigned char b) {
  _asm {
		pushad
		mov  dx,03c8h
		mov  al,index
		out  dx,al   
		inc  dx      
		mov  al,r    
		out  dx,al
		mov  al,g    
		out  dx,al
		mov  al,b    
		out  dx,al		
		popad
  }
}

// MCGA mode should be already set
int loadPaletteMCGA(const char *palettePath) {
  unsigned char palette[768]; // Buffer para 256 colores (256 * 3 = 768 bytes)
  FILE *file;
  int i;
  unsigned char r;
  unsigned char g;
  unsigned char b;
  int temp;

  // Abrir el archivo en modo binario
  file = fopen(palettePath, "rb");
  if (file == NULL) {
    printf("Error: No se pudo abrir el archivo %s\n", palettePath);
    return 1; // Error al abrir
  }

  // Leer los 768 bytes de la paleta
  if (fread(palette, 1, 768, file) != 768) {
    printf("Error: El archivo %s no contiene 768 bytes\n", palettePath);
    fclose(file);
    return 2; // Error de lectura o archivo incompleto
  }

  fclose(file);

  temp = 0;
  for (i = 0; i < 256; i++) {
    r = palette[temp] >> 2;
    temp++;
    g = palette[temp] >> 2;
    temp++;
    b = palette[temp] >> 2;
    temp++;
    // setRGB(i, palette[temp++],palette[temp++],palette[temp++]);
    setRGB((unsigned char)i, r, g, b);
    // printf("%i= %i,%i,%i\n",i, r,g,b);
  }

  return 0; // Éxito
}

// bytes_read is populated
// if size = 0 , calculates size
unsigned char *loadBinaryFile(const char *binaryFilePath, int size) {

  FILE *file;
  unsigned char *tmpbuffer;
  

  file = fopen(binaryFilePath, "rb");
  if (file == NULL) {
    printf("Error al abrir el archivo\n");
    return NULL;
  }

  if (size==0) { // if size param is ==0, we reckong file size
    if (fseek(file, 0, SEEK_END) != 0) {
      printf("Error: cannot move the end of the file\n");
      fclose(file);
      return -1; // Error en fseek
    }

    // Obtener la posición (tamaño del archivo)
    size = ftell(file);

    fseek(file, 0, SEEK_SET);
  }

  // Asignar memoria dinámica para el buffer
  tmpbuffer = (unsigned char *)malloc(size);
  if (tmpbuffer == NULL) {
    printf("Error al asignar memoria\n");
    fclose(file);
    return NULL;
  }

  // Leer el archivo en el buffer
  bytes_read = fread(tmpbuffer, 1, size, file);
  if (bytes_read != size) {
    printf("Error al leer el archivo\n");
    free(tmpbuffer);
    fclose(file);
    return NULL;
  }

  fclose(file);
  return tmpbuffer;
}
