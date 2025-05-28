#ifndef MAIN_H
#define MAIN_H

extern unsigned char ticks;
extern unsigned char musicReplayerEnabled;
extern long bytes_read;

unsigned char *loadBinaryFile(const char *binaryFilePath, int size);

#endif
