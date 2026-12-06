#include "pl011.h"
#include "../etc/delay.h"
#include "../io/dma.h"

void pl011init() {
    mem32write(PL011_BASE + CR, 0);

    mem32write(PL011_BASE + IBRD, 26);
    mem32write(PL011_BASE + FBRD, 3);

    mem32write(PL011_BASE + LCRH, 1 << 4 | 3 << 5); // 8bit, FIFO Enable

    mem32write(PL011_BASE + CR, 1 | 1 << 8 | 1 << 9); // UART Enable, 수신, 송신 활성화

    Delay(500);

    mem32write(PL011_BASE + LCRH, 1 << 4 | 3 << 5); // 8bit, FIFO Enable
}

unsigned int* pl011dma() {
    // UART-DMA 설정
    mem32write(PL011_BASE + IFLS, 0b001 << 3); // RX
    mem32write(PL011_BASE + DMACR, 1);

    // DMA 설정
    unsigned int* CB = dma_struct();

    unsigned int rTI = 0;
    unsigned int rSRC = 0x7E201000 + DR;
    unsigned int* rDEST = kmalloc(1024);
    unsigned int rLength = 4;

    // PERMAP UART.
    // RX = 14
    // TX = 12

    // RX쪽 DMA 설정.
    // 비트 0, 1, 5, 6, 8, 9는 모두 0
    rTI = rTI | (1 << 3); // 쓰기 기다리기
    rTI = rTI | (1 << 4); // DEST에서 받을 때마다 +
    rTI = rTI | (0 << 6); // 이미 0이므로 상관 없음.
    rTI = rTI | (1 << 10); // 제어 신호 읽기.

    // BURST 설정 - 데이터 크기
    rTI = rTI | (0 << 12); // 이미 0이므로 상관 없음. - 1워드씩
    rTI = rTI | (((char)14) << 16); // RX PERMAP.

    CB[0] = rTI;
    CB[1] = rSRC;
    CB[2] = (unsigned int)rDEST | 0xc0000000;
    CB[3] = rLength;

    dma_setcb(0, (unsigned int)CB | 0xc0000000);

    dma_setactive(0, 1);

    return rDEST;
}

void pl011write(char c) {
    PL011Flags Flags = {0};
    Flags.Flags = mem32read(PL011_BASE + FR);

    // TX FIFO가 비어있는지 확인
    // BUSY가 아닌지도 확인
    while ((mem32read(PL011_BASE + FR) & (1 << 5)) != 0);
    mem32write(PL011_BASE + DR, c);
}

char pl011read() {
    while ((mem32read(PL011_BASE + FR) & (1 << 4)) != 0);
    return mem32read(PL011_BASE + DR);
}

void pl011enable() {

}
void pl011disable() {
    
}