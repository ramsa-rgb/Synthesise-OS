#include "mailbox.h"
#include "../../boot.h"
#include "../memory/memory.h"
#include "../cpu/interrupt.h"
#include "../uart/uart.h"
#include "../io/gpio.h"

unsigned int* CommandBuffer = (unsigned int*)BUFFER;

void mailboxinit() {
    // MAILBOX 초기화
    
    // 모든 인터럽트 비활성화 + 초기화
    mem32write(MAILBOX_BASE + MAIL0_CONFIG, 0);
    mem32write(MAILBOX_BASE + MAIL1_CONFIG, 0);

    // MAIL0 비우기
    while ((((mem32read(MAILBOX_BASE + MAIL0_STATUS) >> 30) & 1) == 0)) {
        mem32read(MAILBOX_BASE + MAIL0_READ);
    }

    bootglobal[5] = (unsigned int)kmalloc(4096);
}

void mailboxint() {
    // RX 인터럽트 활성화
    mem32write(MAILBOX_BASE + MAIL0_CONFIG, 1); // RX

    setinterrupt(65, 1);
}

void mailboxisr() {
    unsigned int rMAIL0_STATUS = mem32read(MAILBOX_BASE + MAIL0_STATUS);
    gpioenable(22); // 초록
    
    if (((rMAIL0_STATUS >> 30) & 1) == 0) {
        gpioenable(22); // 초록

        // 읽을 공간이 있다면 -> RX 인터럽트

        unsigned int rMAIL0_READ = mem32read(MAILBOX_BASE + MAIL0_READ);
        if (rMAIL0_READ == (BUFFER | CommandBuffer[7])) {
            bootglobal[6] = CommandBuffer[3];
            kmemcpy((unsigned int)bootglobal[5], (unsigned int)&CommandBuffer[5], CommandBuffer[3]);
        }
    }
}

void get_board_revision() {
    // MAIL0 비우기
    while ((((mem32read(MAILBOX_BASE + MAIL0_STATUS) >> 30) & 1) == 0)) {
        mem32read(MAILBOX_BASE + MAIL0_READ);
    }

    // 헤더
    CommandBuffer[0] = 7 * 4; // Buffer Size
    CommandBuffer[1] = 0; // Call Result
    CommandBuffer[2] = 0x00010002; // Tag

    // 입력, 출력 설정
    CommandBuffer[3] = 4; // Response Size
    CommandBuffer[4] = 0; // Request Size
    CommandBuffer[5] = 0; // Value

    CommandBuffer[6] = 0; // End Tag

    // ISR를 위한 데이터
    CommandBuffer[7] = 0x8; // 채널
    
    // 빌때까지 기다리기
    while (((mem32read(MAILBOX_BASE + MAIL1_STATUS) >> 31) & 1) == 1);

    // DSB
    __asm__ __volatile__(
        "ldr r0, =0\n"
        "mcr p15, 0, r0, c7, c10, 4"
    );
    // GPU 주소와 ARM -> GPU 채널인 8번 적용.
    mem32write(MAILBOX_BASE + MAIL1_WRITE, BUFFER | 0x8);

    // 명령어, 데이터 캐시 무효화
    __asm__ __volatile__ (
        "ldr r0, =0\n"
        "MCR p15, 0, r0, c7, c7, 0"
    );

    print_hex(BUFFER | 0x8);
}