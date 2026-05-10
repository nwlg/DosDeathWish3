
#include "sound.h"
#include "map.h"
#include "main.h"
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <i86.h>



unsigned char *currentMusicVgm;
unsigned long current_music_offset;
unsigned long start_music_offset;
unsigned long current_music_tic;

SampleData samplesSfx[5];          // Tamaño del samples
unsigned char __far *sfxDmaBuffer;
unsigned long sfxDmaPhysicalAddress;
unsigned int sfxDmaBufferSize;

static unsigned short sfxDmaRealSegment;
static unsigned short sfxDmaSelector;
static unsigned int sfxDmaBufferOffset;

static int allocateSfxDmaBuffer(unsigned int size) {
  union REGS regs;
  unsigned long basePhysicalAddress;
  unsigned long allocationSize;
  unsigned int paragraphs;

  if (sfxDmaBuffer != NULL && sfxDmaBufferSize >= size) {
    return 1;
  }

  allocationSize = (unsigned long)size + 0xffffUL;
  paragraphs = (unsigned int)((allocationSize + 15UL) >> 4);

  memset(&regs, 0, sizeof(regs));
  regs.w.ax = 0x0100; // DPMI: allocate DOS memory block
  regs.w.bx = paragraphs;
  int386(0x31, &regs, &regs);
  if (regs.w.cflag != 0) {
    return 0;
  }

  sfxDmaRealSegment = regs.w.ax;
  sfxDmaSelector = regs.w.dx;
  basePhysicalAddress = ((unsigned long)sfxDmaRealSegment) << 4;
  sfxDmaBufferOffset =
      (unsigned int)((0x10000UL - (basePhysicalAddress & 0xffffUL)) & 0xffffUL);

  if (((unsigned long)sfxDmaBufferOffset + size) > allocationSize) {
    sfxDmaBufferOffset = 0;
  }

  sfxDmaPhysicalAddress = basePhysicalAddress + sfxDmaBufferOffset;
  if (((sfxDmaPhysicalAddress & 0xffffUL) + size) > 0x10000UL) {
    return 0;
  }

  sfxDmaBuffer = (unsigned char __far *)MK_FP(sfxDmaSelector, sfxDmaBufferOffset);
  sfxDmaBufferSize = size;
  return 1;
}


/////// samples

//load samples
void loadSamples(){
#if SOUND_ENABLE==1
  unsigned char i;
  unsigned int maxSampleSize;

  samplesSfx[0].buffer=loadBinaryFile("bin\\shotgun.raw",0);
  samplesSfx[0].size = bytes_read;
  samplesSfx[1].buffer=loadBinaryFile("bin\\clubhit.raw",0);
  samplesSfx[1].size = bytes_read;
  samplesSfx[2].buffer=loadBinaryFile("bin\\vesthit.raw",0);
  samplesSfx[2].size = bytes_read;
  samplesSfx[3].buffer=loadBinaryFile("bin\\boom.raw",0);
  samplesSfx[3].size = bytes_read;
  samplesSfx[4].buffer=loadBinaryFile("bin\\gun.raw",0);
  samplesSfx[4].size = bytes_read;

  maxSampleSize = 0;
  for (i = 0; i < 5; i++) {
    if (samplesSfx[i].buffer != NULL && samplesSfx[i].size > maxSampleSize) {
      maxSampleSize = samplesSfx[i].size;
    }
  }

  if (maxSampleSize != 0 && !allocateSfxDmaBuffer(maxSampleSize)) {
    printf("Error: Cannot allocate Sound Blaster DMA buffer\n");
  }
#endif
}

void stopSample(){
// stop playing
  dspWrite(0xD3); // speaker off
}

// write on DSP
void dspWrite(unsigned char cmd) {
  while (inp(SB_WRITE_PORT) & 0x80); // Wait until DSP is ready
  outp(SB_WRITE_PORT, cmd);
}

// read from DSP
unsigned char dspRead() {
  while (!(inp(SB_STATUS_PORT) & 0x80)); // Wait for data
  return inp(SB_READ_PORT);
}

// reset DSP
int dspReset() {
#if SOUND_ENABLE==1
  outp(SB_RESET_PORT, 1);
  delay(10); // Espera breve
  outp(SB_RESET_PORT, 0);
  if (dspRead() == 0xAA) {
      return 1; // Reset exitoso
  }
  return 0;
#else
  return 1;
#endif
}

// set sample freq
void sfxSetSampleRate(unsigned int rate) {
  dspWrite(0x41); // Comando para establecer frecuencia
  dspWrite((rate >> 8) & 0xFF); // Byte alto
  dspWrite(rate & 0xFF);        // Byte bajo
}

// set up DMA
void setupDMA(unsigned long physicalAddress, unsigned int length) {
  unsigned int page = physicalAddress >> 16;
  unsigned int offset = physicalAddress & 0xFFFF;
  unsigned int count = length - 1;

  // disable DMA channel
  outp(DMA_MASK_REG, 0x04 | DMA_CHANNEL);

  // set transfer mode
  outp(DMA_MODE_REG, 0x48 | DMA_CHANNEL); // Modo de lectura, single mode

  // reset DMA low/high byte flip-flop
  outp(DMA_CLEAR_FF_REG, 0);

  // set page
  outp(DMA_PAGE_REG, page);

  // base address
  outp(DMA_ADDR_REG, offset & 0xFF);
  outp(DMA_ADDR_REG, (offset >> 8) & 0xFF);

  // reset DMA low/high byte flip-flop before writing counter
  outp(DMA_CLEAR_FF_REG, 0);

  // setup counter
  outp(DMA_COUNT_REG, count & 0xFF);
  outp(DMA_COUNT_REG, (count >> 8) & 0xFF);

  // enable DMA
  outp(DMA_MASK_REG, DMA_CHANNEL);
}

// plays sample
void playSample(unsigned char sampleNumber) {
#if SOUND_ENABLE==1  
  unsigned char *buffer;
  unsigned int sample_size;

  if (sampleNumber >= 5) {
    return;
  }

  buffer = samplesSfx[sampleNumber].buffer;
  sample_size = samplesSfx[sampleNumber].size;

  if (buffer == NULL || sample_size == 0 || sfxDmaBuffer == NULL ||
      sample_size > sfxDmaBufferSize) {
    return;
  }

  if (((sfxDmaPhysicalAddress & 0xffffUL) + sample_size) > 0x10000UL) {
    return;
  }

  _fmemcpy(sfxDmaBuffer, buffer, sample_size);
  
  // Set up DSP: mono, 8 bits
  dspWrite(0xD0); // halt any previous 8-bit DMA transfer
  dspWrite(0xD1); // enable speaker
  sfxSetSampleRate(11025);

  setupDMA(sfxDmaPhysicalAddress, sample_size);

  // Send play command
  dspWrite(0xC0); // single-cycle DMA command play 8 bits
  dspWrite(0x00); // Mode: mono , no header
  dspWrite((sample_size - 1) & 0xFF);       // lower length
  dspWrite(((sample_size - 1) >> 8) & 0xFF); // hi length
#endif
}





/////// OPL 2/3 music

void muteOpl3() {
  int n;

  // mute
  for (n = 0x40; n < 0x56; n++) {
    oplWrite(n, 0x3f);
  }
  for (n = 0x140; n < 0x156; n++) {
    opl_writeB(n, 0x3f);
  }
}

void oplDelay() { // This is really lame . TODO: improve
  // volatile int i;
  // for (i = 0; i < 6; i++)
  //   ;
}

void oplWrite(unsigned char reg, unsigned char val) {
  outp(OPL_PORT, reg);
  oplDelay();
  outp(OPL_PORT + 1, val);
  oplDelay();
}

void opl_writeB(unsigned char reg, unsigned char val) {
  outp(OPL_PORT_B, reg);
  oplDelay();
  outp(OPL_PORT_B + 1, val);
  oplDelay();
}

void initSound(const char *musicFilePath) {
#if SOUND_ENABLE==1
  unsigned long data_offset;
  unsigned long opl2Freq;


  if (currentMusicVgm != NULL) {
    free(currentMusicVgm);
    currentMusicVgm = NULL;
  }
  currentMusicVgm = loadBinaryFile(musicFilePath, 0);
  current_music_tic = 0;

  if (strncmp((const char *)currentMusicVgm, "Vgm ", 4) != 0) {
    printf("VGM file malformed!\n");
    return;
  }

  data_offset = *(unsigned long *)(currentMusicVgm + 0x34);
  if (data_offset == 0) {
    current_music_offset = 0x40;
  } else {
    current_music_offset = data_offset + 0x34;
  }
  start_music_offset = current_music_offset;

  opl2Freq = *(unsigned long *)(currentMusicVgm + 0x50);
  if (opl2Freq != 0) {// OPL2?
    // Set up OPL2
    opl_writeB(0x05, 0x00);
    printf("Opl2 vgm found\n");
  } else {  // so OPL3!
    // Set up OPL3
    printf("Opl3 vgm detected!\n");
    opl_writeB(0x05, 0x01);
  }
#endif
}

// to be called per frame
void playThatFunkyMusic() {
#if SOUND_ENABLE==1
  unsigned char cmd;
  unsigned char reg;
  unsigned char val;
  unsigned char lo;
  unsigned char hi;
  unsigned short n;

  while (current_music_tic < MUSIC_TICKS_PER_FRAME) {
    cmd = currentMusicVgm[current_music_offset++];

    if (cmd == 0x66) { // Fin de datos
      current_music_offset = start_music_offset;
    } else if (cmd == 0x5E) { // Escribir en banco 0 de OPL3
      reg = currentMusicVgm[current_music_offset++];
      val = currentMusicVgm[current_music_offset++];
      oplWrite(reg, val);
    } else if (cmd == 0x5A) { // Comando OPL2: escribir registro
      reg = currentMusicVgm[current_music_offset++];
      val = currentMusicVgm[current_music_offset++];
      oplWrite(reg, val);
    } else if (cmd == 0x5F) { // Escribir en banco 1 de OPL3
      reg = currentMusicVgm[current_music_offset++];
      val = currentMusicVgm[current_music_offset++];
      opl_writeB(reg, val);
    } else if (cmd == 0x61) { // Espera n samples
      lo = currentMusicVgm[current_music_offset++];
      hi = currentMusicVgm[current_music_offset++];
      n = lo | (hi << 8);
      current_music_tic += n;
    } else if (cmd == 0x62) { // Espera 1/60s (735 samples)
      current_music_tic += 735;
    } else if (cmd == 0x63) { // Espera 1/50s (882 samples)
      current_music_tic += 882;
    } else {
      // Ignorar otros comandos
    }
  }

  current_music_tic = current_music_tic - MUSIC_TICKS_PER_FRAME;
#endif
}
