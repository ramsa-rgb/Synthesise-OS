#include "drivers/memory/mmu.h"
#include "drivers/memory/memory.h"
#include "drivers/io/gpio.h"
#include "drivers/io/mmc.h"
#include "drivers/io/dma.h"
#include "drivers/uart/uart.h"
#include "drivers/uart/pl011.h"
#include "drivers/etc/string.h"

void start() {
    // RAM의 쓰레기 값들을 0으로 초기화.
    for (int i=0; i<0xB80000; i++) {
        ((volatile unsigned long long*)0x02800000)[i] = 0;
    }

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

    char* Text0 = (char*)kmalloc(16);
    char* Text1 = (char*)kmalloc(16);
    char* Text2 = (char*)kmalloc(16);
    char* Text3 = (char*)kmalloc(16);
    char* Text4 = (char*)kmalloc(16);
    string* str0 = createstring(Text0);
    string* str1 = createstring(Text1);
    string* str2 = createstring(Text2);
    string* str3 = createstring(Text3);
    string* str4 = createstring(Text4);

    uart_init();
    unsigned int* List = mmc_init();

    print_str(Heap1);
    print_c('\r'); 
    print_c('\n');
    htos(str0, List[0]);
    htos(str1, List[1]);
    htos(str2, List[2]);
    htos(str3, List[3]);
    htos(str4, List[4]);

    print_str(Text0);
    print_c('\r'); 
    print_c('\n');
    print_str(Text1);
    print_c('\r'); 
    print_c('\n');
    print_str(Text2);
    print_c('\r'); 
    print_c('\n');
    print_str(Text3);
    print_c('\r'); 
    print_c('\n');
    print_str(Text4);
    print_c('\r'); 
    print_c('\n');

    //char* config = (char*)mmc_read(List[4], 0);
    //print_str(config);
    
    //dma_enable(0);
    //unsigned int* dmaresult = pl011dma();

    dma_enable(0);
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

    dma_setactive(0, 1); // DMA 성공 !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

    print_str(Text0);
    print_c('\r'); 
    print_c('\n');

    print_c('D');
    print_c('O');
    print_c('N');
    print_c('E');
    print_c('\r');
    print_c('\n');

    gpiomode(4, OUTPUT);
    gpiomode(17, OUTPUT);

    gpiomode(27, INPUT);
    gpioenable(4);
    //gpioenable(17);

    for (int i = 0; i<49999; i++);

    if (gpioread(27) == ENABLE) {
        gpioenable(17);
    }

    while (1) {

    }
}