#ifndef PRINTER_H
#define PRINTER_H

void getReadyPrinterForNextOutput();
void initPrinterArea();
void writeOnPrinterArea(unsigned char *str);
void updatePrinterAreaIfStillWritting();

#endif
