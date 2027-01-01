#include "interrupt.h"
#include "../io/gpio.h"
#include "../uart/pl011.h"
#include "../mailbox/mailbox.h"
#include "../../boot.h"

void irq_isr() {
    //gpioenable(17);
    
    if (isinterrupt(57) == 1) {
        pl011isr();
    }
    if (isinterrupt(65) == 1) {
        //gpioenable(22);
        mailboxisr();
    }
}

void interrupt_init() {
    // 인터럽트 벡터는 main.s에 의해 설정됨. (VBAR 포함)
    __asm__ __volatile__ ("cpsie if\n");
}

void setinterrupt(char interrupt, char enable) {
    short offset = 0;
    char irq = interrupt;

    if (interrupt > 63) {
        offset += 0x8; // Basic IRQs
        irq -= 64;
    } else if (interrupt > 31) {
        offset += 0x4; // IRQs 2
        irq -= 32;
    } else {
        offset += 0x0; // IRQs 1
    }

    // uart_int는 IRQ 57.
    if (enable == 1) {
        unsigned int IRQ = mem32read(INTBASE + ENABLEIRQ + offset);
        IRQ = IRQ | (1 << irq);

        mem32write(INTBASE + ENABLEIRQ + offset, IRQ);
    } else if (enable == 0) {
        unsigned int IRQ = mem32read(INTBASE + DISABLEIRQ + offset);
        IRQ = IRQ & ~(1 << irq);

        mem32write(INTBASE + DISABLEIRQ + offset, IRQ);
    }
}

int isinterrupt(char interrupt) {
    unsigned int rPending = 0;
    char irq = interrupt;

    if (interrupt > 63) {
        rPending = mem32read(INTBASE + 0x200);
        irq -= 64;
    } else if (interrupt > 31) {
        rPending = mem32read(INTBASE + PENDINGIRQ + 0x4);
        irq -= 32;
    } else {
        rPending = mem32read(INTBASE + PENDINGIRQ);
    }

    if (((rPending >> irq) & 1) == 1) {
        return 1;
    } else {
        return 0;
    }
}