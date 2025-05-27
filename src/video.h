#ifndef VIDEO_H
#define VIDEO_H

#define SCREEN_AREA 0xa000
#define SCREEN_LIN_ADDR ((SCREEN_AREA) << 4)
#define SCREEN_SIZE 320 * 200
#define GAME_SCREEN_WIDTH 320
#define BACKGROUNDMAP_MAX_WIDTH 9*320
#define BACKGROUNDMAP_MAX_HEIGHT 128

extern unsigned char frameBufferOnRam[64000+(32*200+32*200)]; // (32*200+32*200) are extra side buffer
extern unsigned char *backgroundMap;
extern unsigned char *dashboard;
extern unsigned char *fullMiniMapBitmapOnRam;

extern unsigned short currentMapPivot;
extern unsigned char scrollDirection;       // 0 right , 1 left

extern long bytes_read;

void set_video_mode(short mode);
void waitVBlank();
void overwriteBufferWithAnotherBuffer(unsigned char *dest, unsigned char *src);
void overwriteBufferWithAnotherBufferExt(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth);
void overwriteBufferWithAnotherBufferExtClipped(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow);
void overwriteBufferWithAnotherBufferExtClippedReverse(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow);
void reverse_memcpy(void *dst, const void *src, unsigned short n);
void copy_rotated_map_portion_plus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height);
void copy_rotated_map_portion_minus90(unsigned char *dest, unsigned char *src, int src_x, int src_y, int dest_x, int dest_y, int copy_width, int copy_height);
void paint4x4SquareAtMiniMapXY(unsigned char column, unsigned char row, unsigned char color);

void dumpBufferToVideo(unsigned char *src);
void blitSpriteOnBuffer(unsigned char *dst, const unsigned char *sprite, int x,
                        int y, int width, int height);
void setRGB(unsigned char index, unsigned char r, unsigned char g,
            unsigned char b);
int loadPaletteMCGA(const char *palettePath);
unsigned char *loadBinaryFile(const char *binaryFilePath, int size);

#endif
