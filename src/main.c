#include "actors.h"
#include "glmain.h"
#include "video.h"
#include "sound.h"
#include <dos.h>
#include <i86.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


unsigned char ticks;
unsigned char musicReplayerEnabled;
long bytes_read;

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

int main(void) {

  ticks = 0;
  musicReplayerEnabled = 0;
  initStatusAndSubStatus();
  currentMapPivot = 0; // Map start position
  scrollDirection = 0; // move scroll right

  if (!dspReset()) {
    printf("Error: Cannot reset Sound Blaster 16\n");
    return 1;
  }

  loadSamples();
  playSample(SFX_BITVISION_SOFTWARE);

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
