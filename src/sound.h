#ifndef SOUND_H
#define SOUND_H

#define SOUND_ENABLE  1   //0 false


// Sfx stuff

// Sfx samples
#define SFX_SHOTGUN  0
#define SFX_CLUBHIT  1
#define SFX_VESTHIT  2
#define SFX_BOOM     3
#define SFX_GUN      4

#define SB_RESET_PORT 0x226  // Puerto de reset (base + 6)
#define SB_READ_PORT  0x22A  // Puerto de lectura (base + A)
#define SB_WRITE_PORT 0x22C  // Puerto de escritura (base + C)
#define SB_STATUS_PORT 0x22E // Puerto de estado (base + E)

#define DMA_CHANNEL 1        // Canal DMA para 8 bits
#define DMA_PAGE_REG 0x83    // Registro de página para canal 1
#define DMA_ADDR_REG 0x02    // Registro de dirección para canal 1
#define DMA_COUNT_REG 0x03   // Registro de contador para canal 1
#define DMA_MODE_REG 0x0B    // Registro de modo DMA
#define DMA_MASK_REG 0x0A    // Registro de máscara DMA
#define DMA_CLEAR_FF_REG 0x0C // Registro para resetear low/high flip-flop
typedef struct {
    unsigned int size;
    unsigned char *buffer;
  } SampleData;


// Opl3/2 stuff
#define MUSIC_TICKS_PER_FRAME       630 //44100 Hz / 70 Hz = 630 samples
#define OPL_PORT 0x388
#define OPL_PORT_B 0x38A

  
 

extern unsigned char *currentMusicVgm;
extern unsigned long current_music_offset;
extern unsigned long start_music_offset;
extern unsigned long current_music_tic;

extern SampleData samplesSfx[5];   
extern unsigned char __far *sfxDmaBuffer;
extern unsigned long sfxDmaPhysicalAddress;
extern unsigned int sfxDmaBufferSize;


// Sfx
void loadSamples();
void dspWrite(unsigned char cmd);
int dspReset();
void playSample(unsigned char sampleNumber);

// Opl2/3
void muteOpl3();
void oplDelay();
void oplWrite(unsigned char reg, unsigned char val);
void opl_writeB(unsigned char reg, unsigned char val);
void initSound(const char *musicFilePath);
void playThatFunkyMusic();

#endif
