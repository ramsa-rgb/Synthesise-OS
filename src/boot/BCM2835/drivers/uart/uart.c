#include "uart.h"

#include "../etc/string.h"

#include "mini.h"
#include "pl011.h"

// 1이면 Mini, 0이면 PL011.
// #define UARTMODE 0

void uart_init() {
    #if UARTMODE == 1
        miniinit();
    #else
        pl011init();
    #endif
}

void print_hex(unsigned int ui) {
    char* hexchar = (char*)kmalloc(16);
    string* str = createstring(hexchar);

    htos(str, ui);

    print_str(hexchar);

    kfree((unsigned int*)hexchar);

    print_c('\r');
    print_c('\n');
}

// 문자를 씁니다.
void print_c(char c) {
    #if UARTMODE == 1
        miniwrite(c);
    #else
        pl011write(c);
    #endif
}

// 문자를 \0까지 씁니다.
void print_str(char* c) {
    int i = 0;
    while (1) {
        #if UARTMODE == 1
            miniwrite(c[i]);
        #else
            pl011write(c[i]);
        #endif
        if (c[i] == '\0') {
            break;
        }
        i++;
    }
}

// 문자를 반환합니다.
char read_c() {
    
}
// 받은 문자를 \0 까지 모아서 힙에 저장합니다.
char* read_str() {
    
}