#include "dma.h"
#include "../etc/delay.h"

/* 0x0 Tranfer Infomation
0x4 Source Address - 가상주소 X
0x8 Dest Address - 가상주소 X
0xc Transfer Length
0x10 2D Mode Stride
0x14 Next Control Block Address
단순한 dma control struct 공간 만들기.
*/
void* dma_struct() {
    // 0x0 Tranfer Infomation
    // 0x4 Source Address - 가상주소 X
    // 0x8 Dest Address - 가상주소 X
    // 0xc Transfer Length
    // 0x10 2D Mode Stride
    // 0x14 Next Control Block Address

    return kmalloc(0x20);
}

void dma_setcb(short block, unsigned int address) {
    unsigned int offset = 0;

    if (block == 15) {
        offset = DMA_BASE_DMA15;
    } else {
        offset = DMA_BASE_DMA0 + (0x100 * block);
    }

    mem32write(offset + CONBLK_AD, address);
}

// 이전의 인터럽트, FIFO 리셋
void dma_reset(unsigned int offset) {
    unsigned int rCS = 0;
    rCS = (rCS & ~(1 << 31)) | (1 << 31); // Reset Bit

    mem32write(offset + CS, rCS);

    Delay(5);
}

// 0 ~ 15
void dma_enable(short block) {
    unsigned int offset = 0;

    if (block == 15) {
        offset = DMA_BASE_DMA15;
    } else {
        offset = DMA_BASE_DMA0 + (0x100 * block);
    }

    // 채널 활성화 (컨트롤러)
    unsigned int rENABLE = mem32read(DMA_BASE_DMA0 + DMAENABLE);
    rENABLE = rENABLE & ~(1 << block) | (1 << block);
    mem32write(DMA_BASE_DMA0 + DMAENABLE, rENABLE);

    Delay(5);

    // 채널 리셋
    dma_reset(offset);

    Delay(5);
}

// 1이면 active.
void dma_setactive(short block, char active) {
    unsigned int offset = 0;

    if (block == 15) {
        offset = DMA_BASE_DMA15;
    } else {
        offset = DMA_BASE_DMA0 + (0x100 * block);
    }

    if (active == 1) {
        mem32write(offset + CS, 1);
    } else {
        mem32write(offset + CS, 0);
    }
}