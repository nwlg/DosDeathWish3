
#include "text.h"
#include "main.h"
#include "video.h"
#include <string.h>

unsigned char *font6x6;
unsigned char *fontb6x6;
unsigned char textBuffer[TEXT_AREA_WIDTH * TEXT_AREA_HEIGHT];
int scrollOffset = 0;

void loadFont() { 
    font6x6 = loadBinaryFile("bin\\font6x6.raw", 0); 
    fontb6x6 = loadBinaryFile("bin\\fontb6x6.raw", 0);
}

// TODO: optimize to assembly!!!!
void paintCharacter6x6AtAddrTransparent(
  unsigned char *dst, char character,
  unsigned int destWidth, unsigned char *font) { // TODO: optimize (character * 36)
  unsigned char srcCurrentRow;
  unsigned char *src;
  int i;

  src = font + ((character - 48) * 36);

  for (srcCurrentRow = 0; srcCurrentRow < 6; srcCurrentRow++) {
    for (i = 0; i < 6; i++) {
      if (*src != 0) {
        *dst = *src; // Copy byte
      }
      dst++;
      src++;
    }
    dst += destWidth - 6;
  }
  // overwriteBufferWithAnotherBufferExtClipped(dst, font + ((character-48) * 36), 6, 6, destWidth, 6); // This is the non transparent version!!
}

void printString6x6(unsigned char *dst, const char *str, unsigned char *font) {
    while (*str != '\0') {
        if (*str != ' ') {
            paintCharacter6x6AtAddrTransparent(dst, *str, GAME_SCREEN_WIDTH + 64, font); // Dibuja el carácter actual
        }
        dst += 7;  
        str++;     
    }
}

// 45 + 1 chars on dest-> 46*7(each character is 6 px wide + 1 px empty space) = 322 px
void printString6x6ScrollDemo(unsigned char *dst, const char *str, unsigned char *font) {
    while (*str != '\0') {
        if (*str != ' ') {
            paintCharacter6x6AtAddrTransparent(dst, *str, TEXT_AREA_WIDTH, font); // Dibuja el carácter actual
        }
        dst += 7;  
        str++;     
    }
}

void copyTextBufferToFrameBufferTransparent( unsigned char *frameBuffer, unsigned char *textBuffer, int destX, int destY, int width,int scrollOffset)
{
    int y, x;
    for (y = 0; y < TEXT_AREA_HEIGHT; y++) {
        unsigned char *src = textBuffer + y * TEXT_AREA_WIDTH + scrollOffset;
        unsigned char *dst = frameBuffer + (destY + y) * FRAMEBUFFER_STRIDE + destX;

        for (x = 0; x < width; x++) {
            unsigned char pixel = src[x];
            if (pixel != 0) {
                dst[x] = pixel;
            }
        }
    }
}



void updateScrollingText(const char *fullText) {

    int phraseLengthInPixels = strlen(fullText) * 7; 

    memset(textBuffer, 0, TEXT_AREA_WIDTH * TEXT_AREA_HEIGHT);

    printString6x6ScrollDemo(textBuffer, fullText, font6x6);

    copyTextBufferToFrameBufferTransparent(frameBufferOnRam,textBuffer,50, 120,VISIBLE_WIDTH,scrollOffset);

    scrollOffset++;

    if (scrollOffset >= phraseLengthInPixels + SPACE_BETWEEN) {
        scrollOffset = 0;
    }
}

