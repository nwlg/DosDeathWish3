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
