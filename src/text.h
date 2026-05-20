#ifndef TEXT_H
#define TEXT_H

#define TEXT_AREA_HEIGHT 6
#define FRAMEBUFFER_STRIDE 384     //bytes framebuffer row RAM(320+32+32) 
#define SCREEN_HEIGHT 200 
#define SPACE_BETWEEN 50           //px in blank between repetitions of text
#define VISIBLE_WIDTH 320 

#define TEXT_AREA_WIDTH 3000       //text to show

extern unsigned char *font6x6;
extern unsigned char *fontb6x6;
extern unsigned char textBuffer[TEXT_AREA_WIDTH * TEXT_AREA_HEIGHT];
extern int phraseLengthInPixels;
extern const char *demoText;

void loadFont();
void paintCharacter6x6AtAddrTransparent(unsigned char *dst, char character, unsigned int destWidth, unsigned char *font);
void printString6x6(unsigned char *dst, const char *str, unsigned char *font);
void printString6x6ScrollDemo(unsigned char *dst, const char *str, unsigned char *font);
void copyTextBufferToFrameBufferTransparent( unsigned char *frameBuffer, unsigned char *textBuffer, int destX, int destY, int width,int scrollOffset);
void resetScrollingText();
void updateScrollingText();
#endif
