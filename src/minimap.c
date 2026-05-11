#include "minimap.h"
#include "actors.h"
#include "glmain.h"
#include "map.h"
#include "video.h"
#include <string.h>

static int paintItemOrBoss(unsigned char valueItemsMap, unsigned char dx,
                           unsigned char dy);
static int paintDoorOnMiniMap(unsigned char doorsFlags, unsigned char dx,
                              unsigned char dy, unsigned char defaultColor,
                              int x, int y);
static void copy_rotated_map_portion_plus90(unsigned char *dest,
                                            unsigned char *src, int src_x,
                                            int src_y, int dest_x, int dest_y,
                                            int copy_width, int copy_height,
                                            int dest_width);
static void copy_rotated_map_portion_minus90(unsigned char *dest,
                                             unsigned char *src, int src_x,
                                             int src_y, int dest_x, int dest_y,
                                             int copy_width, int copy_height,
                                             int dest_width);
static void paint4x4SquareAtMiniMapXY(unsigned char column, unsigned char row,
                                      unsigned char color);

void initFirstTimeOnMemoryBitmapMiniMap() {
  int x, dx;
  int y, dy;
  int u;
  int v;
  unsigned char value;
  unsigned char valueItemsMap;
  unsigned char multicolorValue;
  unsigned char doorsFlags;

  // Clean full on-memory minimap bitmap
  memset(fullMiniMapBitmapOnRam, 0x01,
         MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);
  memset(fullMiniMapBitmapOnRamMulticolor, 0x01,
         MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);
  memset(fullMiniMapBitmapItemsAndPersistentActors,
         0x00, // this layer is transparent by default
         MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT);

  // reading masterMap (MASTER_MAP_WIDTH*MASTER_MAP_HEIGHT) and writing on
  // fullMiniMapBitmapOnRam (MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH *
  // MINI_MAP_ONMEMORY_BITMAP_PIXELS_HEIGHT)
  for (y = 0; y < MASTER_MAP_HEIGHT; y++) {
    for (x = 0; x < MASTER_MAP_WIDTH; x++) {
      // Obtener el valor del byte en masterMap
      value =
          masterMap[y * MASTER_MAP_WIDTH + x]; // TODO: optimize? probably not
      doorsFlags = value & 0x0F;               // 4 bits for doors flags

      multicolorValue = ((value & 0xc0) >> 6) +
                        COLOR_BASE_MINIMAP_INDOORS;//WHITE_COLOUR; // 0,1,2,3 + WHITE_COLOUR = white r g b

      valueItemsMap = mapItems[y * MASTER_MAP_WIDTH +
                               x]; // 1-8 pickable items, 16 boss alive

      // Copiar ese valor a un bloque de 4x4 en fullMiniMapBitmapOnRam
      for (dy = 0; dy < 4; dy++) {
        for (dx = 0; dx < 4; dx++) {
          u = x * 4 + dx +
              8; // +8 because 2 4x4 blocks right (to center bitmap)
          v = y * 4 + dy + 8; // +8 because 2 4x4 blocks down (to center bitmap)
          fullMiniMapBitmapOnRam[v * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH +
                                 u] =
              (value & 0xc0) == 0
                  ? WHITE_COLOUR
                  : paintDoorOnMiniMap(doorsFlags, dx, dy, BLACK_COLOUR, x, y);

          fullMiniMapBitmapOnRamMulticolor
              [v * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + u] =
                  (value & 0xc0) == 0
                      ? WHITE_COLOUR
                      : paintDoorOnMiniMap(doorsFlags, dx, dy, multicolorValue,
                                           x, y);

          fullMiniMapBitmapItemsAndPersistentActors
              [v * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + u] = paintItemOrBoss(
                  valueItemsMap, dx, dy); // 1-8 pickable items, 16 boss alive
        }
      }
    }
  }
}

static int paintItemOrBoss(unsigned char valueItemsMap, unsigned char dx,
                    unsigned char dy) {

  if (valueItemsMap > 0 && valueItemsMap < 9 && (dx == 1 || dx == 2) &&
      (dy == 1 || dy == 2)) {
    return YELLOW_COLOUR; // 1-8 pickable items
  }
  if (valueItemsMap == 16 && (dx == 1 || dx == 2) && (dy == 1 || dy == 2)) {
    return PURPLE_COLOUR; // 16 boss alive
  }
  return 0; // no item or boss,  transparent
}

static int paintDoorOnMiniMap(unsigned char doorsFlags, unsigned char dx,
                       unsigned char dy, unsigned char defaultColor, int x,
                       int y) {

  // if defautColor is BLACK_COLOUR means we are painting minimap Exterior (from
  // street POV)
  //  we don't want to paint interior doors!!!

  // North Door
  if ((doorsFlags & 0x01) != 0 && dy == 0 && (dx == 1 || dx == 2)) {
    // return ORANGE_COLOUR; // North Door
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y - 1) * MASTER_MAP_WIDTH) + x]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }
  // South Door
  if ((doorsFlags & 0x04) != 0 && dy == 3 && (dx == 1 || dx == 2)) {
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y + 1) * MASTER_MAP_WIDTH) + x]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }
  // East Door
  if ((doorsFlags & 0x02) != 0 && (dy == 1 || dy == 2) && (dx == 3)) {
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y)*MASTER_MAP_WIDTH) + x + 1]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }
  // West Door
  if ((doorsFlags & 0x08) != 0 && (dy == 1 || dy == 2) && (dx == 0)) {
    if (defaultColor == BLACK_COLOUR &&
        !((masterMap[((y)*MASTER_MAP_WIDTH) + x - 1]) & 0xc0) == 0) {
      return BLACK_COLOUR;
    } else {
      return ORANGE_COLOUR;
    }
  }

  ////////////////////////////////////////////////////////////////////************************************************************** */
  if (y==0 || x>20 || y>16 || x==0){
    return BLACK_COLOUR; // no door, but we are on the left side of the map
  } else {
    return defaultColor; // no door
  }
}

void updateDetailMiniMapOnScreenByLookAtDirection() {

  unsigned char *whatMiniMapBitmap;

  whatMiniMapBitmap =
      (masterMap[getMasterMapXYOffset(masterMapLocationX, masterMapLocationY)] &
       0xc0) == 0
          ? fullMiniMapBitmapOnRam
          : fullMiniMapBitmapOnRamMulticolor; // use street or indoors MiniMap

  // 7 by 7 positions from the map
  // onmemory mini map bitmap is 7*4 x 7*4  28x28 portion
  // based on masterMapLocationX & masterMapLocationY
  switch (lookAtDirection) {
  case LOOKAT_NORTH:
    // the two +8 offsets are because map has 2 rows/columns extra
    // up,down,left,right
    overwriteBufferWithAnotherBufferExtClipped(
        frameBufferOnRam + 32 + (160 - 14) + (384 * 150),
        whatMiniMapBitmap +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, GAME_SCREEN_WIDTH + 64,
        7 * 4);
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    overwriteBufferWithAnotherBufferExtClipped(
        onScreenMiniMapBitmapItemsAndBossesSprite,
        fullMiniMapBitmapItemsAndPersistentActors +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, 7 * 4, 7 * 4);

    break;
  case LOOKAT_EAST:
    copy_rotated_map_portion_plus90(
        frameBufferOnRam, whatMiniMapBitmap, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 32 + 160 - 14, 150, 4 * 7, 4 * 7, (320 + 64));
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    copy_rotated_map_portion_plus90(
        onScreenMiniMapBitmapItemsAndBossesSprite, fullMiniMapBitmapItemsAndPersistentActors, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 0, 0, 4 * 7, 4 * 7, 4*7);
    break;
  case LOOKAT_SOUTH:
    // the two +8 offsets are because map has 2 rows/columns extra
    // up,down,left,right
    overwriteBufferWithAnotherBufferExtClippedReverse(
        frameBufferOnRam + 32 + (160 - 14) + (384 * 150),
        whatMiniMapBitmap +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
        MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, GAME_SCREEN_WIDTH + 64,
        7 * 4);
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    overwriteBufferWithAnotherBufferExtClippedReverse(
        onScreenMiniMapBitmapItemsAndBossesSprite,
        fullMiniMapBitmapItemsAndPersistentActors +
            ((((masterMapLocationY - 3) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX - 3) << 2) + 8,
            MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH, 7 * 4, 7 * 4, 7 * 4);
    break;
  case LOOKAT_WEST:
    copy_rotated_map_portion_minus90(
        frameBufferOnRam, whatMiniMapBitmap, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 32 + 160 - 14, 150, 4 * 7, 4 * 7, (320 + 64));
    // update onScreenMiniMapBitmapItemsAndBossesSprite with partial
    // fullMiniMapBitmapItemsAndPersistentActors
    copy_rotated_map_portion_minus90(
        onScreenMiniMapBitmapItemsAndBossesSprite, fullMiniMapBitmapItemsAndPersistentActors, (masterMapLocationX - 3) << 2,
        (masterMapLocationY - 3) << 2, 0, 0, 4 * 7, 4 * 7, 4*7);
    break;
  }
}

// This is based on masterMapLocationX,masterMapLocationY
// removes item or boss from fullMiniMapBitmapItemsAndPersistentActors
void cleanItemOrBossFromFullMiniMapBitmapItemsAndPersistentActors(int actorIndex){
  int offset;
  offset = (((actorList[actorIndex].actorMapY<< 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
                                           (actorList[actorIndex].actorMapX<<2) + 8 + MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + 1;

  fullMiniMapBitmapItemsAndPersistentActors[offset] = 0; // transparent
  fullMiniMapBitmapItemsAndPersistentActors[offset+1] = 0; // transparent
  fullMiniMapBitmapItemsAndPersistentActors[offset+MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH] = 0; // transparent
  fullMiniMapBitmapItemsAndPersistentActors[offset+MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH+1] = 0; // transparent

}



void updateProtaBlinkOnMiniMap() {
  unsigned char onColor;

  //take color from minimap
  onColor = *(fullMiniMapBitmapOnRamMulticolor +
            ((((masterMapLocationY) << 2) + 8) *
             MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH) +
            ((masterMapLocationX) << 2) + 8);


  if (minimapLayersStatus & 0x01) { // 0
    paint4x4SquareAtMiniMapXY(3, 3, onColor);
  } else {
    paint4x4SquareAtMiniMapXY(3, 3, GREEN_COLOUR);
  }
  // turn status
  minimapLayersStatus = (minimapLayersStatus & 0xFE) |
                        (!(minimapLayersStatus & 0x01)); // oposite b0
}

void updateMinimapLayerItemsAndBosses() {
  // dump onScreenMiniMapBitmapItemsAndBossesSprite Sprite on the screen
  // location where minimap detail is displayed
  if ((minimapLayersStatus & 0x01)!=0) {
    blitSpriteOnBuffer(frameBufferOnRam,
                       onScreenMiniMapBitmapItemsAndBossesSprite, 32 + 146, 150,
                       7 * 4, 7 * 4);
  } else {
    updateDetailMiniMapOnScreenByLookAtDirection(); //repaint minimap without items & bosses
  }
}

static void copy_rotated_map_portion_plus90(unsigned char *dest, unsigned char *src,
                                     int src_x, int src_y, int dest_x,
                                     int dest_y, int copy_width,
                                     int copy_height, int dest_width) {
  int y, x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x = src_x + 8;
  src_y = src_y + 8;
  for (x = src_x + copy_width - 1; x >= src_x; x--) {
    for (y = src_y; y < src_y + copy_height; y++) {
      dest[(dest_pixel_y * dest_width) + dest_pixel_x] =
          src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
      dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}

static void copy_rotated_map_portion_minus90(unsigned char *dest, unsigned char *src,
                                      int src_x, int src_y, int dest_x,
                                      int dest_y, int copy_width,
                                      int copy_height, int dest_width) {
  int y, x;
  int dest_pixel_x, dest_pixel_y;

  // Copiar píxel por píxel con rotación de 90 grados hacia la derecha
  dest_pixel_y = dest_y;
  dest_pixel_x = dest_x;
  src_x = src_x + 8;
  src_y = src_y + 8;
  for (x = src_x; x < src_x + copy_width; x++) {
    for (y = src_y + copy_height - 1; y >= src_y; y--) {
      dest[(dest_pixel_y * dest_width) + dest_pixel_x] =
          src[y * MINI_MAP_ONMEMORY_BITMAP_PIXELS_WIDTH + x];
      dest_pixel_x++;
    }
    dest_pixel_y++;
    dest_pixel_x = dest_x;
  }
}

// Función para copiar n bytes desde src (en orden inverso) a dst (en orden
// ascendente)
void reverse_memcpy(void *dst, const void *src, unsigned short n) {
  unsigned short i;

  unsigned char *d = (unsigned char *)dst;             // Puntero al destino
  const unsigned char *s = (const unsigned char *)src; // Puntero al origen
  s += n - 1;                                          // Mover src al final

  for (i = 0; i < n; i++) {
    d[i] = s[-i]; // Copiar desde el final de src hacia atrás
  }
}

static void paint4x4SquareAtMiniMapXY(unsigned char column, unsigned char row,
                               unsigned char color) {
  int x, y;

  unsigned char *ptr = frameBufferOnRam + 32 + (160 - 14) + (384 * 150) +
                       row * 4 * 384 + column * 4;
  memset(ptr, color, 4);
  ptr = ptr + 384;
  memset(ptr, color, 4);
  ptr = ptr + 384;
  memset(ptr, color, 4);
  ptr = ptr + 384;
  memset(ptr, color, 4);
}
