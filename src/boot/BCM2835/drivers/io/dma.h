#ifndef DMA_H
#define DMA_H

#include "../memory/memory.h"

#define DMA_BASE_DMA0 0x7E007000 - MEMOFFSET
#define DMA_BASE_DMA15 0x7EE05000 - MEMOFFSET


// Register Offset

#define CS 0x0
#define CONBLK_AD 0x4
#define TI 0x8
#define SOURCE_AD 0xc
#define DEST_AD 0x10
#define TXFR_LEN 0x14
#define STRIDE 0x18
#define NEXTCONBK 0x1c
#define DEBUG 0x20

#define INT_STATUS 0xfe0
#define DMAENABLE 0xff0

// Transfer Infomation

#define INTEN (1 << 0)
#define TDMODE (1 << 1)

void dma_setcb(short block, unsigned int address);
void dma_reset(unsigned int offset);
void dma_enable(short block);
void* dma_struct();
void dma_setactive(short block, char active);

#endif