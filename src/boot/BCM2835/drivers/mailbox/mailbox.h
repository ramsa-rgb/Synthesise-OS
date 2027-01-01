#ifndef MAILBOX_H
#define MAILBOX_H

#include "../memory/memory.h"

#define BUFFER 0x026E3000

#define MAILBOX_BASE 0x7E00B880 - MEMOFFSET

// MAIL0 GPU -> ARM
#define MAIL0_READ 0x00
#define MAIL0_PEEK 0x10
#define MAIL0_SENDER 0x14
#define MAIL0_STATUS 0x18
#define MAIL0_CONFIG 0x1C

// MAIL1 ARM -> GPU
#define MAIL1_WRITE 0x20
#define MAIL1_PEEK 0x30
#define MAIL1_SENDER 0x34
#define MAIL1_STATUS 0x38
#define MAIL1_CONFIG 0x3C

void mailboxinit();
void mailboxint();
void mailboxisr();

void get_board_revision();

#endif