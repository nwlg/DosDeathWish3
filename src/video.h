#ifndef VIDEO_H
#define VIDEO_H

#define SCREEN_AREA 0xa000
#define SCREEN_LIN_ADDR ((SCREEN_AREA) << 4)
#define SCREEN_SIZE 320 * 200
#define GAME_SCREEN_WIDTH 320
#define BACKGROUNDMAP_MAX_WIDTH 9*320
#define BACKGROUNDMAP_MAX_HEIGHT 128

#define DASHBOARD_WEAPON_X 187
#define DASHBOARD_WEAPON_Y 174


#define BLACK_COLOUR    1
#define WHITE_COLOUR    254
#define RED_COLOUR      32
#define GREEN_COLOUR    201
#define BLUE_COLOUR     138
#define ORANGE_COLOUR   180
#define YELLOW_COLOUR   244
#define PURPLE_COLOUR   55
#define COLOR_BASE_MINIMAP_INDOORS 92;//124

#define PRINTER_PAPER_COLOR 210

#define HEIGHTBAR  7

extern unsigned char frameBufferOnRam[64000+(32*200+32*200)]; // (32*200+32*200) are extra side buffer
extern unsigned char *backgroundMap;
extern unsigned char *dashboard;
extern unsigned char *bulletproofVest;
extern unsigned char *injuryBarEmpty;
extern unsigned char *injuryBarFull;
extern unsigned char *compass;
extern unsigned char *xFace;
extern unsigned char *weaponsOnDashboard;
extern unsigned char *fullMiniMapBitmapOnRam;
extern unsigned char *fullMiniMapBitmapOnRamMulticolor;
extern unsigned char *fullMiniMapBitmapItemsAndPersistentActors;
extern unsigned char *onScreenMiniMapBitmapItemsAndBossesSprite; // this guy has got transparent pixels (value 0x00)

extern unsigned short currentMapPivot;
extern unsigned char scrollDirection;       // 0 right , 1 left

extern unsigned char *printerAreaBuffer; //114x38
extern unsigned char currentPrinterAreaYStep;
extern unsigned char messageToPrintOutOnPrinter[255];
extern unsigned char queuedMessagesToPrintOutOnPrinter[4][255];
extern unsigned char queuedPrinterMessagesCount;
extern unsigned char currentPrinterCharacterX;
extern unsigned char *currentPrinterTextCharacterToPrintPtr;

void set_video_mode(short mode);
void waitVBlank();
void overwriteBufferWithAnotherBuffer(unsigned char *dest, unsigned char *src);
void overwriteBufferWithAnotherBufferExt(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth);
void overwriteBufferWithAnotherBufferExtClipped(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow);
void overwriteBufferWithAnotherBufferExtClippedReverse(unsigned char *dest, unsigned char *src, unsigned short srcRowWidth, unsigned char srcRows, unsigned int destWidth, unsigned short amountSrcBytesPerRow);

void dumpBufferToVideo(unsigned char *src);
void blitSpriteOnBuffer(unsigned char *dst, const unsigned char *sprite, int x,
                        int y, int width, int height);
void setRGB(unsigned char index, unsigned char r, unsigned char g,
            unsigned char b);
int loadPaletteMCGA(const char *palettePath);

unsigned char drawBulletImpact(void);

void drawInjuryBar(unsigned char *barFullInjury, unsigned char damageValue);

#define getBulletproofVestOffset(x, y) (((y) << 5) + ((y) << 3) + (x)) // y*40 + x

#endif
