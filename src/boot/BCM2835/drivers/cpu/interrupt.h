#ifndef INT_H
#define INT_H

#include "../memory/memory.h"

#define INTBASE 0x7e00b000 - MEMOFFSET
#define ENABLEIRQ 0x210
#define DISABLEIRQ 0x21c
#define PENDINGIRQ 0x204

void interrupt_init();
void setinterrupt(char interrupt, char enable);
int isinterrupt(char interrupt);

#endif