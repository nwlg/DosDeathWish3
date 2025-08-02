#ifndef TEXT_H
#define TEXT_H

extern unsigned char *font6x6;

void loadFont();
void paintCharacter6x6AtAddrTransparent(unsigned char *dst, char character, unsigned int destWidth);
void printString6x6(unsigned char *dst, const char *str);

#endif
