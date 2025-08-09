
#include "text.h"
#include "main.h"
#include "video.h"

unsigned char *font6x6;
unsigned char *fontb6x6;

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
        dst += 7;  // Avanza 7 bytes (6 píxeles de ancho + 1 píxel de separación)
        str++;     // Pasa al siguiente carácter del string
    }
}

