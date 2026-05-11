#include "printer.h"
#include "glmain.h"
#include "text.h"
#include "video.h"
#include <stdlib.h>
#include <string.h>

void getReadyPrinterForNextOutput() {
  currentPrinterAreaYStep = 0;
  currentPrinterCharacterX = 0;
  currentPrinterTextCharacterToPrintPtr = messageToPrintOutOnPrinter;
  updateRequests &= 0xFFDF; // 1101 1111 forces clean update request bit 5
}

void initPrinterArea() {
  printerAreaBuffer = (unsigned char *)malloc(114 * 38);

  memset(printerAreaBuffer, PRINTER_PAPER_COLOR, 114 * 38);
  queuedPrinterMessagesCount = 0;

  getReadyPrinterForNextOutput();
  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 160) + 44,
                                      printerAreaBuffer, 114, 38,
                                      GAME_SCREEN_WIDTH + 64);
}

void writeOnPrinterArea(unsigned char *str) {

  if ((updateRequests & 0x0020) != 0) { // 5th bit
    if (queuedPrinterMessagesCount < 4) {
      strcpy(queuedMessagesToPrintOutOnPrinter[queuedPrinterMessagesCount], str);
      queuedPrinterMessagesCount++;
    }
    return;                             // printer busy
  }
  updateRequests |= 0x0020;                // add request, set bit
  strcpy(messageToPrintOutOnPrinter, str); // store string to print out
}

void updatePrinterAreaIfStillWritting() {
  if ((updateRequests & 0x0020) == 0) { // 5th bit
    return;                             // printer is not in use
  }

  // we need to make room first 7 Y lines
  if (currentPrinterAreaYStep != 7) { // if it's 7 means scrolling up is over
    // move one line up the whole buffer
    memcpy(printerAreaBuffer, printerAreaBuffer + 114,
           114 * 37); // move up everything one line
    memset(printerAreaBuffer + (114 * 37), PRINTER_PAPER_COLOR,
           114); // fills last line with PRINTER_PAPER_COLOR
    currentPrinterAreaYStep++;
  } else { // currentPrinterAreaYStep==7
    if (*currentPrinterTextCharacterToPrintPtr != ' ') {
      paintCharacter6x6AtAddrTransparent(
          printerAreaBuffer + (114 * (37 - 7)) + (currentPrinterCharacterX * 7),
          *currentPrinterTextCharacterToPrintPtr, 114, font6x6);
    }
    currentPrinterCharacterX++;
    currentPrinterTextCharacterToPrintPtr++;

    if (*currentPrinterTextCharacterToPrintPtr == 0) {
      if (queuedPrinterMessagesCount != 0) {
        int queuedMessageIndex;
        strcpy(messageToPrintOutOnPrinter, queuedMessagesToPrintOutOnPrinter[0]);
        for (queuedMessageIndex = 1;
             queuedMessageIndex < queuedPrinterMessagesCount;
             queuedMessageIndex++) {
          strcpy(queuedMessagesToPrintOutOnPrinter[queuedMessageIndex - 1],
                 queuedMessagesToPrintOutOnPrinter[queuedMessageIndex]);
        }
        queuedPrinterMessagesCount--;
        currentPrinterAreaYStep = 0;
        currentPrinterCharacterX = 0;
        currentPrinterTextCharacterToPrintPtr = messageToPrintOutOnPrinter;
      } else {
        getReadyPrinterForNextOutput();
      }
    } else if ((currentPrinterCharacterX % 16) == 0) { // 16 characters max
      currentPrinterAreaYStep = 0;
      currentPrinterCharacterX = 0;
    }
  }

  // paint printerAreaBuffer
  overwriteBufferWithAnotherBufferExt(frameBufferOnRam + (384 * 160) + 45,
                                      printerAreaBuffer, 114, 38,
                                      GAME_SCREEN_WIDTH + 64);

  // printString6x6(frameBufferOnRam + (384 * 160) + 44, "PAPA CRISTOBAL");
}
