#include "actors.h"
#include "glmain.h"
#include "video.h"
#include "sound.h"
#include <dos.h>
#include <i86.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "collision.h"
#include <dos.h>
#include <time.h>

#include <conio.h>

unsigned char ticks;
unsigned char musicReplayerEnabled;
long bytes_read;
unsigned char keyPressed;

//figlet -w 160 -f banner text

/*
Game Screen:
  Background: Tiles 16x16
      16 (original 15) width x 8 height (256x128)
*/

void waitNFrames(int frames) {
  int i;
  for (i = 0; i < frames; i++) {
    waitVBlank();
  }
}

// void printSortedActors() {
//   int i;
//   printf("Actores ordenados por posición X:\n");
//   for (i = 0; i < MAX_NUMBER_ACTORS; i++) {
//       unsigned char idx = actorsSortByStreetX[i];
//       printf("Índice: %d, Id: %d, X: %d Location: %d\n", idx, actorList[idx].Id, actorList[idx].X.Xbytes.X, actorList[idx].IndexAtActorsSortByStreetX);
//   }
// }

// unsigned long get_bios_ticks() {
//   union REGS regs;
//   regs.w.ax = 0x0000; // Función 0x00 de int 0x1A: obtener ticks
//   int386(0x1A, &regs, &regs);
//   return ((unsigned long)regs.w.cx << 16) | regs.w.dx;
// }


void __interrupt __far my_keyboard_handler(void) {  
  unsigned char temp,k;

  k = inp(0x60); // Leer código de escaneo del teclado
  // clear buffer
  outp(0x61, (temp = inp(0x61)) | 0x80);
  outp(0x61, temp);


  keyPressed = k;
  // if ((k & 0x80)==0) {
  //   keyPressed = k & 0x7f;
  // } else {
  //   keyPressed = 0;
  // }
  
  // Enviar EOI al PIC  
  outp(0x20, 0x20);
}


/*
#######                                                           
#       #    # ##### #####  #   #    #####   ####  # #    # ##### 
#       ##   #   #   #    #  # #     #    # #    # # ##   #   #   
#####   # #  #   #   #    #   #      #    # #    # # # #  #   #   
#       #  # #   #   #####    #      #####  #    # # #  # #   #   
#       #   ##   #   #   #    #      #      #    # # #   ##   #   
####### #    #   #   #    #   #      #       ####  # #    #   #   
*/                           
int main(void) {  
  void (__interrupt __far *prev_int_09)();

  bytes_read=0;
  prev_int_09 = _dos_getvect( 0x09);
  _dos_setvect(0x09,my_keyboard_handler);

  // Seed the random number generator
  srand((unsigned int)time(NULL));
  // Let's try not to use much this rand() stuff. Just initializing stuff, so shouldn't be called per frame
  // TODO: create our own randomizing system

  ticks = 0;
  musicReplayerEnabled = 0;
  initStatusAndSubStatus();
  currentMapPivot = 0; // Map start position
  scrollDirection = 0; // move scroll right
  highScore = 0;

  if (!dspReset()) {
    printf("Error: Cannot reset Sound Blaster 16\n");
    return 1;
  }

  loadSamples();
  //playSample(SFX_BITVISION_SOFTWARE);

  memset(frameBufferOnRam,1,64000+(32*200+32*200));
  while (1) {
    waitVBlank();
    dumpBufferToVideo(frameBufferOnRam+32);
    if (musicReplayerEnabled!=0){
      playThatFunkyMusic();
    }

    if (backgroundMap != NULL) {
      //clean
      overwriteBufferWithAnotherBufferExt(
          frameBufferOnRam+32, backgroundMap + currentMapPivot,
          BACKGROUNDMAP_MAX_WIDTH, 128, GAME_SCREEN_WIDTH+64);
    }

    gameLogicMain();
    ticks++;
  }

  _dos_setvect( 0x09, prev_int_09 );
  return 0;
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
      return NULL; // Error en fseek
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

void waitForKeyPress(){
    debugKeyPressed = getControllerStatus();
  while (debugKeyPressed==getControllerStatus()){
  }
}

void delayALot(){
  int i;
  for (i=0;i<10000000;i++){}
  for (i=0;i<10000000;i++){}
}
