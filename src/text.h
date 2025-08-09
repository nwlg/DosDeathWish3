#ifndef TEXT_H
#define TEXT_H

extern unsigned char *font6x6;
extern unsigned char *fontb6x6;

void loadFont();
void paintCharacter6x6AtAddrTransparent(unsigned char *dst, char character, unsigned int destWidth, unsigned char *font);
void printString6x6(unsigned char *dst, const char *str, unsigned char *font);

#endif
