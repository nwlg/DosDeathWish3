#include "video.h"
#include "map.h"
#include <dos.h>
#include <i86.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

unsigned char frameBufferOnRam[64000 + (32 * 200 + 32 * 200)]; // (32*200+32*200) are extra side buffer
unsigned char *backgroundMap;                                  // current whole street bitmap is stored in here
unsigned char *dashboard;
unsigned char *bulletproofVest;
unsigned char *injuryBarEmpty;
unsigned char *injuryBarFull;
unsigned char *compass;
unsigned char *xFace;
unsigned char *weaponsOnDashboard;
unsigned char *fullMiniMapBitmapOnRam;
unsigned char *fullMiniMapBitmapOnRamMulticolor;
unsigned char *fullMiniMapBitmapItemsAndPersistentActors;
unsigned char *onScreenMiniMapBitmapItemsAndBossesSprite; // this guy has got transparent pixels (value 0x00)
unsigned short currentMapPivot;
unsigned char scrollDirection;

unsigned char *printerAreaBuffer; // 114x38
unsigned char currentPrinterAreaYStep;
unsigned char messageToPrintOutOnPrinter[255];
unsigned char queuedMessagesToPrintOutOnPrinter[4][255];
unsigned char queuedPrinterMessagesCount;
unsigned char currentPrinterCharacterX;
unsigned char *currentPrinterTextCharacterToPrintPtr;

void set_video_mode(short mode)
{
  _asm {
        mov ax, mode
        int 10h
  }
}

void waitVBlank()
{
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

void overwriteBufferWithAnotherBuffer(unsigned char *dest, unsigned char *src)
{
  memcpy(dest, src, 64000);
}

void overwriteBufferWithAnotherBufferExt(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth)
{
  unsigned char srcCurrentRow;

  for (srcCurrentRow = 0; srcCurrentRow < srcRows; srcCurrentRow++)
  {
    memcpy(dest, src, srcRowWidth);
    dest += destWidth;
    src += srcRowWidth;
  }
}

void overwriteBufferWithAnotherBufferExtClipped(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow)
{
  unsigned char srcCurrentRow;

  for (srcCurrentRow = 0; srcCurrentRow < srcRows; srcCurrentRow++)
  {
    memcpy(dest, src, amountSrcBytesPerRow);
    dest += destWidth;
    src += srcRowWidth;
  }
}

void overwriteBufferWithAnotherBufferExtClippedReverse(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow)
{
  unsigned char srcCurrentRow;

  src = src + (srcRowWidth * (srcRows - 1));
  for (srcCurrentRow = srcRows; srcCurrentRow > 0; srcCurrentRow--)
  {
    reverse_memcpy(dest, src, amountSrcBytesPerRow);
    dest += destWidth;
    src -= srcRowWidth;
  }
}

void dumpBufferToVideo(unsigned char *src)
{
  unsigned char dstCurrentRow;
  unsigned char *ptr = (char *)SCREEN_LIN_ADDR;

  for (dstCurrentRow = 0; dstCurrentRow < 200; dstCurrentRow++)
  {
    memcpy(ptr, src, 320);
    ptr += 320;
    src += 64 + 320;
  }
}

void blitSpriteOnBuffer(unsigned char *dst, const unsigned char *sprite, int x,
                        int y, int width, int height)
{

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
        push edi // Guardar EDI original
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
        pop ecx              // Restaurar ECX (i)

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
            unsigned char b)
{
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
int loadPaletteMCGA(const char *palettePath)
{
  unsigned char palette[768]; // Buffer para 256 colores (256 * 3 = 768 bytes)
  FILE *file;
  int i;
  unsigned char r;
  unsigned char g;
  unsigned char b;
  int temp;

  // Abrir el archivo en modo binario
  file = fopen(palettePath, "rb");
  if (file == NULL)
  {
    printf("Error: No se pudo abrir el archivo %s\n", palettePath);
    return 1; // Error al abrir
  }

  // Leer los 768 bytes de la paleta
  if (fread(palette, 1, 768, file) != 768)
  {
    printf("Error: El archivo %s no contiene 768 bytes\n", palettePath);
    fclose(file);
    return 2; // Error de lectura o archivo incompleto
  }

  fclose(file);

  temp = 0;
  for (i = 0; i < 256; i++)
  {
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

unsigned char drawBulletImpact()
{
  unsigned char retVal;

  int x, y;
  // 8 To avoid the first 8 columns and the last 8 columns,
  // 5 to avoid the first 5 rows and the last 5 rows and so the balls only intercept in the bullet proof vest
  x = 8 + rand() % (31 - 8);
  y = 5 + rand() % (35 - 5);

  if (bulletproofVest[getBulletproofVestOffset(x, y)]!= 3 && 
  bulletproofVest[getBulletproofVestOffset(x+1, y)]!= 3 && 
  bulletproofVest[getBulletproofVestOffset(x, y+1)]!= 3 && 
  bulletproofVest[getBulletproofVestOffset(x+1, y+1)]!= 3) {
    retVal = 0; // first time impact
  } else {
    retVal = 1; // already impacted
  }

  // first line 2 pixels of the bullets
  bulletproofVest[getBulletproofVestOffset(x, y)] = 3;
  bulletproofVest[getBulletproofVestOffset(x + 1, y)] = 3;

  // second line
  bulletproofVest[getBulletproofVestOffset(x, y + 1)] = 3;
  bulletproofVest[getBulletproofVestOffset(x + 1, y + 1)] = 3;

  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 149) + 32 + 269,
                                      bulletproofVest, 40, 40, GAME_SCREEN_WIDTH + 64);
  return retVal;
}


void drawInjuryBar(unsigned char *barFullInjury, unsigned char damageValue){
  
  unsigned char barWidthToDraw;


  if (damageValue < 100 ){
     damageValue = damageValue; 
  } else if (damageValue >= 175){
    damageValue = 0;
  }else {
    damageValue = 99;
  }

  // Clean previous bar
  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 152) + 32 + 83, injuryBarEmpty,50, HEIGHTBAR, GAME_SCREEN_WIDTH + 64);
  // Each horizontal pixel represents 2 life points
  barWidthToDraw = damageValue >> 1; // divide by 2
  overwriteBufferWithAnotherBufferExtClipped(frameBufferOnRam + (384 * 152) + 32 + 83 , barFullInjury, 50, HEIGHTBAR, GAME_SCREEN_WIDTH + 64, barWidthToDraw);
}
