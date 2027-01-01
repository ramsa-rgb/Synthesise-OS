#include "pl011.h"

#include "../etc/delay.h"
#include "../io/dma.h"
#include "../cpu/interrupt.h"
#include "../../boot.h"
#include "../io/gpio.h"

void pl011init() {
    mem32write(PL011_BASE + CR, 0);

    mem32write(PL011_BASE + IBRD, 26);
    mem32write(PL011_BASE + FBRD, 3);

    mem32write(PL011_BASE + LCRH, 1 << 4 | 3 << 5); // 8bit, FIFO Enable

    mem32write(PL011_BASE + CR, 1 | 1 << 8 | 1 << 9); // UART Enable, 수신, 송신 활성화

    Delay(500);

    mem32write(PL011_BASE + LCRH, 0 << 4 | 3 << 5); // 8bit, FIFO Disable
}

void pl011int() {
    unsigned int rIMSC = mem32read(PL011_BASE + IMSC);

    rIMSC = rIMSC | (1 << 6); // RX 타임아웃 - FIFO에 데이터가 있고, 일정 시간이 지나고 유후상태면 출력.
    rIMSC = rIMSC | (1 << 4); // RX 인터럽트

    mem32write(PL011_BASE + IMSC, rIMSC);

    setinterrupt(57, 1);

    bootglobal[1] = (unsigned int)kmalloc(512); // RX
    bootglobal[2] = 0; // RX 크기
    bootglobal[3] = (unsigned int)kmalloc(512); // TX
    bootglobal[4] = 0; // TX 크기
}

void pl011intprint(char* str) {
    // 데이터 준비
    
    bootglobal[4] = GetHeapSize((unsigned int*)str);
    kmemcpy(bootglobal[3], (unsigned int)str, bootglobal[4]);

    unsigned int rIMSC = mem32read(PL011_BASE + IMSC);
    rIMSC |= (1 << 5);

    mem32write(PL011_BASE + IMSC, rIMSC);
}

void pl011isr() {
    unsigned int rMIS = mem32read(PL011_BASE + MIS);

    gpioenable(17); // 파랑

    if (((rMIS >> 4) & 1) == 1) {
        // RX

        gpioenable(27); // 빨강
        unsigned int size = 0;
        unsigned char* RX = (unsigned char*)bootglobal[1];

        while (1) {
            unsigned int rFR = mem32read(PL011_BASE + FR);
            if (((rFR >> 4) & 1) == 1) {
                // 비어있으면 탈출.
                break;
            }

            char data = (char)mem32read(PL011_BASE + DR);
            RX[size] = data;

            size++;
        }
        bootglobal[2] = size;
        
        mem32write(PL011_BASE + ICR, (1 << 4));
    } else if (((rMIS >> 5) & 1) == 1) {
        // TX
        unsigned int size = bootglobal[4];
        unsigned char* TX = (unsigned char*)bootglobal[3];

        for (int i=0; i < size; i++) {
            pl011write(TX[i]);
        }
        
        unsigned int rIMSC = mem32read(PL011_BASE + IMSC);
        rIMSC &= ~(1 << 5);
        
        mem32write(PL011_BASE + ICR, (1 << 5));
        mem32write(PL011_BASE + IMSC, rIMSC);
    } else if (((rMIS >> 5) & 1) == 1) {

        gpioenable(22); // 초록
        // RX Timeout
        // FIFO에 있는데 처리가 안됬을 때,
        unsigned int size = 0;
        unsigned char* RX = (unsigned char*)bootglobal[1];

        while (1) {
            unsigned int rFR = mem32read(PL011_BASE + FR);
            if (((rFR >> 4) & 1) == 1) {
                // 비어있으면 탈출.
                break;
            }

            char data = (char)mem32read(PL011_BASE + DR);
            RX[size] = data;

            size++;
        }
        bootglobal[2] = size;

        mem32write(PL011_BASE + ICR, (1 << 6));
    }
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