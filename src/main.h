#ifndef MAIN_H
#define MAIN_H

extern unsigned char ticks;
extern unsigned char musicReplayerEnabled;
extern long bytes_read;
extern unsigned char keyPressed;

unsigned char *loadBinaryFile(const char *binaryFilePath, int size);
void waitForKeyPress();
void delayALot();
#endif
