#include "drivers/memory/mmu.h"
#include "drivers/memory/memory.h"

#include "drivers/io/gpio.h"
#include "drivers/io/mmc.h"
#include "drivers/io/dma.h"

#include "drivers/uart/uart.h"
#include "drivers/uart/pl011.h"

#include "drivers/etc/string.h"
#include "drivers/etc/delay.h"

#include "drivers/cpu/interrupt.h"

#include "drivers/mailbox/mailbox.h"

unsigned int* bootglobal;

void start() {
    // RAM의 쓰레기 값들을 0으로 초기화.
    // main.s으로 이동
    /*for (int i=0; i<0x3800000; i++) {
        ((volatile unsigned long long*)0x00010000)[i] = 0;
    }*/

    // I/O 메모리는 32MB
    // 커널 영역은 8MB 크기
    CreateKernelPage(0x00000000, 0x00000000, 8); // Code
    CreateKernelPage(0x00800000, 0x00800000, 32); // Stack
    CreateKernelPage(0x02800000, 0x02800000, 184); // Heap
    CreateDevicePage(0x0E000000, 0x20000000, 16); // Device

    CreateUserPage(0x20000000, 0x10000000, 255); // User

    EnableMMU();
}
void main() {
    unsigned int vbar = 0;
    __asm__ __volatile__ (
        "mrc p15, 0, %0, c12, c0, 0" 
        : "=r" (vbar)  // 출력 피연산자: 범용 레지스터 값을 memory에 기록
        :                // 입력 피연산자: 없음
        :                // Clobber 리스트: 없음
    );

    bootglobal = kmalloc(4 * 16);

    bootglobal[0] = vbar;
    
    gpiomode(14, ALT0);
    gpiomode(15, ALT0);

    gpiopullsettings(14, PullDisable);
    gpiopullsettings(15, PullDisable);

    char* Heap1 = (char*)kmalloc(32);
    Heap1[0] = 'S';
    Heap1[1] = 'y';
    Heap1[2] = 'n';
    Heap1[3] = 't';
    Heap1[4] = 'h';
    Heap1[5] = 'e';
    Heap1[6] = 'i';
    Heap1[7] = 's';
    Heap1[8] = 'e';
    Heap1[9] = ' ';
    Heap1[10] = 'O';
    Heap1[11] = 'S';
    Heap1[12] = ' ';
    Heap1[13] = 'B';
    Heap1[14] = 'o';
    Heap1[15] = 'o';
    Heap1[16] = 't';
    Heap1[17] = 'l';
    Heap1[18] = 'o';
    Heap1[19] = 'a';
    Heap1[20] = 'd';
    Heap1[21] = 'e';
    Heap1[22] = 'r';
    Heap1[23] = ' ';
    Heap1[24] = '1';
    Heap1[25] = '.';
    Heap1[26] = '0';
    Heap1[27] = '.';
    Heap1[28] = '0';
    Heap1[29] = '\0';

    uart_init();
    pl011int();

    mmc_init();

    mailboxinit();
    mailboxint();

    interrupt_init();

    print_str(Heap1);

    print_hex(mem32read(MAILBOX_BASE + MAIL0_STATUS));
    print_hex(mem32read(MAILBOX_BASE + MAIL1_STATUS));

    get_board_revision();

    print_hex(mem32read(MAILBOX_BASE + MAIL0_STATUS));
    print_hex(mem32read(MAILBOX_BASE + MAIL1_STATUS));

    unsigned int* CommandBuffer = (unsigned int*)BUFFER;

    //char* config = (char*)mmc_read(List[4], 0);
    //print_str(config);

    /*dma_enable(0);
    unsigned int* CB = dma_struct();

    unsigned int rTI = 0;
    unsigned int rSRC = (unsigned int)Text0;
    unsigned int* rDEST = kmalloc(16);
    unsigned int rLength = 16;

    rTI = rTI | (1 << 3);
    rTI = rTI | (1 << 5);
    rTI = rTI | (1 << 9);

    CB[0] = rTI;
    CB[1] = rSRC | 0xc0000000;
    CB[2] = (unsigned int)rDEST | 0xc0000000;
    CB[3] = rLength;

    dma_setcb(0, (unsigned int)CB | 0xc0000000);

    dma_setactive(0, 1); // DMA 성공 !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!*/

    print_c('D');
    print_c('O');
    print_c('N');
    print_c('E');
    print_c('\r');
    print_c('\n');

    gpiomode(4, OUTPUT);
    gpiomode(17, OUTPUT);
    gpiomode(27, OUTPUT);
    gpiomode(22, OUTPUT);

    char* str0 = (char*)kmalloc(16);
    str0[0] = 'H';
    str0[1] = 'e';
    str0[2] = 'l';
    str0[3] = 'l';
    str0[4] = 'o';
    str0[5] = ',';
    str0[6] = ' ';
    str0[7] = 'W';
    str0[8] = 'o';
    str0[9] = 'r';
    str0[10] = 'l';
    str0[11] = 'd';
    str0[12] = '!';
    str0[13] = '\0';

    pl011intprint(str0);

    //for (int i = 0; i<49999; i++);

    //if (gpioread(27) == ENABLE) {
    //    gpioenable(17);
    //}

    /*// CPSR
    __asm__ __volatile__ (
        "mrs r1, cpsr\n"
        "ldr r0, =0x026e0000\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e0000));

    // SCTLR
    __asm__ __volatile__ (
        "mrc p15, 0, r1, c1, c0, 0\n"
        "ldr r0, =0x026e0004\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e0004));

    // ACTLR
    __asm__ __volatile__ (
        "mrc p15, 0, r1, c1, c0, 1\n"
        "ldr r0, =0x026e0008\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e0008));

    // TTBR0
    __asm__ __volatile__ (
        "mrc p15, 0, r1, c2, c0, 0\n"
        "ldr r0, =0x026e000c\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e000c));

    // TTBR1
    __asm__ __volatile__ (
        "mrc p15, 0, r1, c2, c0, 1\n"
        "ldr r0, =0x026e0010\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e0010));

    // TTBCR
    __asm__ __volatile__ (
        "mrc p15, 0, r1, c2, c0, 2\n"
        "ldr r0, =0x026e0014\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e0014));

    // DACR
    __asm__ __volatile__ (
        "mrc p15, 0, r1, c3, c0, 0\n"
        "ldr r0, =0x026e0018\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e0018));

    // VBAR
    __asm__ __volatile__ (
        "mrc p15, 0, r1, c12, c0, 0\n"
        "ldr r0, =0x026e001c\n"
        "str r1, [r0]\n"
    );
    print_hex(mem32read(0x026e001c));

    print_hex(mem32read(0x0e00B200)); // IRQ Basic Pending
    print_hex(mem32read(0x0e00B204)); // IRQ Pending 1
    print_hex(mem32read(0x0e00B208)); // IRQ Pending 2
    print_hex(mem32read(0x0e00B20C)); // FIQ Control

    print_hex(mem32read(0x0e00B210)); // Enable IRQ 1
    print_hex(mem32read(0x0e00B214)); // Enable IRQ 2
    print_hex(mem32read(0x0e00B218)); // Enable Basic IRQ

    print_hex(mem32read(0x0e201018)); // FR
    print_hex(mem32read(0x0e201034)); // IFLS
    print_hex(mem32read(0x0e201038)); // IMSC
    print_hex(mem32read(0x0e20103C)); // RIS
    print_hex(mem32read(0x0e201040)); // MIS

    print_hex(mem32read(0x000080C8));
    print_hex(mem32read(0x000080CC));
    print_hex(mem32read(0x000080D0));
    print_hex(mem32read(0x000080D4));
    print_hex(mem32read(0x000080D8));
    print_hex(mem32read(0x000080DC));
    print_hex(mem32read(0x000080E0));
    print_hex(mem32read(0x000080E4));

    print_c('E');
    print_c('N');
    print_c('D');
    print_c('\r');
    print_c('\n');*/

    while (1) {
        for (unsigned int i = 0; i < bootglobal[2]; i++) {
            char* data = (char*)bootglobal[1];
            print_c(data[i]);
        }

        for (unsigned int i = 0; i < bootglobal[6]; i++) {
            print_hex(mem32read(bootglobal[5]));
            bootglobal[6] = 0;
        }
        

        // WFI
        __asm__ __volatile__ (
            "LDR r0, =0x0\n"
            "MCR p15, 0, r0, c7, c10, 4\n" // DSB
            "MCR p15, 0, r0, c7, c0, 4" // WFI
        );
    }
}