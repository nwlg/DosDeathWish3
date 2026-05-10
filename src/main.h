#ifndef MAIN_H
#define MAIN_H

extern unsigned char ticks;
extern unsigned char musicReplayerEnabled;
extern long bytes_read;
extern volatile unsigned char keyPressed;
extern volatile unsigned char keyboardState[128];
extern volatile unsigned char lastMakeScan;

unsigned char *loadBinaryFile(const char *binaryFilePath, int size);
void waitForKeyPress();
void delayALot();
#endif
