#ifndef BOOT_H
#define BOOT_H

extern unsigned int* bootglobal;

// bootglobal[0] VBAR
// bootglobal[1] RX Buffer Pointer
// bootglobal[2] RX Size
// bootglobal[3] TX Buffer Pointer
// bootglobal[4] TX Size
// bootglobal[5] Mailbox Value Pointer
// bootglobal[6] Mailbox Value Size

#endif