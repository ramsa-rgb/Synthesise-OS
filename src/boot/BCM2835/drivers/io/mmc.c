#include "mmc.h"
#include "gpio.h"
#include "../memory/memory.h"
#include "../uart/uart.h"
#include "../etc/delay.h"
#include "../etc/string.h"

void mmc_init() {
    // Arasan SDHCI
    gpiomode(48, ALT3);
    gpiomode(49, ALT3);
    gpiomode(50, ALT3);
    gpiomode(51, ALT3);
    gpiomode(52, ALT3);
    gpiomode(53, ALT3);

    gpiopullsettings(48, PullDisable);
    gpiopullsettings(49, PullUp);
    gpiopullsettings(50, PullUp);
    gpiopullsettings(51, PullUp);
    gpiopullsettings(52, PullUp);
    gpiopullsettings(53, PullUp);

    // Wi-Fi 비활성화
    gpiomode(34, INPUT);
    gpiomode(35, INPUT);
    gpiomode(36, INPUT);
    gpiomode(37, INPUT);
    gpiomode(38, INPUT);
    gpiomode(39, INPUT);

    // eMMC 리셋 요청
    mem32write(MMC_BASE + CONTROL1, mem32read(MMC_BASE + CONTROL1) | (1 << 24));
    while (((mem32read(MMC_BASE + CONTROL1) >> 24) & 1) == 1);

    // 클럭 모드 정하기
    mem32write(MMC_BASE + CONTROL1, mem32read(MMC_BASE + CONTROL1) | (0 << 5) | (1 << 6) | (0x39 << 8) | 1);
    while (((mem32read(MMC_BASE + CONTROL1) >> 1) & 1) == 0);

    // 나가는 클럭 활성화
    mem32write(MMC_BASE + CONTROL1, mem32read(MMC_BASE + CONTROL1) | (1 << 2));

    // 인터럽트 활성화 및 마스크
    mem32write(MMC_BASE + IRPT_EN, 0xFFFFFFFF);
    mem32write(MMC_BASE + IRPT_MASK, 0xFFFFFFFF);
    
    // CMD0, GO_IDLE_STATE 보내기
    mem32write(MMC_BASE + CMDTM, (0 << 24));
    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);
    
    // CMD8, SEND_IF_COND 보내기
    // ** SD 2.0v 지원 없음. **
    mem32write(MMC_BASE + ARG1, 0xAA | (1 << 8));
    mem32write(MMC_BASE + CMDTM, (8 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    if ((mem32read(MMC_BASE + RESP0) & 0x1aa) == 0x1aa) {
        print_c('2');
        print_c('.');
        print_c('0');
        print_c(' ');
        print_c('s');
        print_c('d');
        print_c('c');
        print_c('a');
        print_c('r');
        print_c('d');
        print_c('\r');
        print_c('\n');
    } else {
        print_c('N');
        print_c('o');
        print_c('t');
        print_c(' ');
        print_c('2');
        print_c('.');
        print_c('0');
        print_c(' ');
        print_c('s');
        print_c('d');
        print_c('c');
        print_c('a');
        print_c('r');
        print_c('d');
        print_c('\r');
        print_c('\n');

        while (1) {}
    }

    // CMD55, APP_CMD 보내기 | ACMD41을 위해
    mem32write(MMC_BASE + ARG1, 0);
    mem32write(MMC_BASE + CMDTM, (55 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    // ACMD41, SD_SEND_OP_COND 보내기
    mem32write(MMC_BASE + ARG1, 0x00300000 | (0 << 24) | (1 << 28) | (1 << 30));
    mem32write(MMC_BASE + CMDTM, (41 << 24) | (0b10 << 16));

    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    while (((mem32read(MMC_BASE + RESP0) >> 31) & 1) == 0) {
        // CMD55, APP_CMD 보내기 | ACMD41을 위해
        mem32write(MMC_BASE + ARG1, 0);
        mem32write(MMC_BASE + CMDTM, (55 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

        while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

        mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

        // ACMD41, SD_SEND_OP_COND 보내기
        mem32write(MMC_BASE + ARG1, 0x00300000 | (0 << 24) | (1 << 28) | (1 << 30));
        mem32write(MMC_BASE + CMDTM, (41 << 24) | (0b10 << 16));

        while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

        mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

        Delay(150);
    }

    // ** SDSC 지원 X **
    if ((((mem32read(MMC_BASE + RESP0) >> 30) & 1) == 0)) {
        print_c('N');
        print_c('o');
        print_c('t');
        print_c(' ');
        print_c('S');
        print_c('D');
        print_c('H');
        print_c('C');
        print_c('/');
        print_c('S');
        print_c('D');
        print_c('X');
        print_c('C');
        print_c(' ');
        print_c('s');
        print_c('d');
        print_c('c');
        print_c('a');
        print_c('r');
        print_c('d');
        print_c('\r');
        print_c('\n');

        while (1)
        {
            /* code */
        }
    } else {
        print_c('S');
        print_c('D');
        print_c('H');
        print_c('C');
        print_c('/');
        print_c('S');
        print_c('D');
        print_c('X');
        print_c('C');
        print_c(' ');
        print_c('s');
        print_c('d');
        print_c('c');
        print_c('a');
        print_c('r');
        print_c('d');
        print_c('\r');
        print_c('\n');
    }

    // CMD2, ALL_SEND_CID 보내기
    mem32write(MMC_BASE + ARG1, 0);
    mem32write(MMC_BASE + CMDTM, (2 << 24) | (0b01 << 16) | (1 << 19));

    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);
    
    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    unsigned int* CID = kmalloc(0x10);
    CID[0] = mem32read(MMC_BASE + RESP0);
    CID[1] = mem32read(MMC_BASE + RESP1);
    CID[2] = mem32read(MMC_BASE + RESP2);
    CID[3] = mem32read(MMC_BASE + RESP3);

    print_c('C');
    print_c('I');
    print_c('D');
    print_c(':');
    print_c('\r');
    print_c('\n');

    print_hex(CID[0]);
    print_hex(CID[1]);
    print_hex(CID[2]);
    print_hex(CID[3]);

    // CMD3, SEND_RELATIVE_ADDR
    mem32write(MMC_BASE + ARG1, 0);
    mem32write(MMC_BASE + CMDTM, (3 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    unsigned int RCA = mem32read(MMC_BASE + RESP0);

    print_c('R');
    print_c('C');
    print_c('A');
    print_c('\r');
    print_c('\n');

    print_hex(RCA);

    // CMD9, SEND_CSD 보내기
    mem32write(MMC_BASE + ARG1, RCA & 0xFFFF0000);
    mem32write(MMC_BASE + CMDTM, (9 << 24) | (0b01 << 16) | (1 << 19));

    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);
    
    unsigned int* CSD = kmalloc(0x10);
    CSD[0] = mem32read(MMC_BASE + RESP0);
    CSD[1] = mem32read(MMC_BASE + RESP1);
    CSD[2] = mem32read(MMC_BASE + RESP2);
    CSD[3] = mem32read(MMC_BASE + RESP3);

    print_c('C');
    print_c('S');
    print_c('D');
    print_c(':');
    print_c('\r');
    print_c('\n');

    print_hex(CSD[0]);
    print_hex(CSD[1]);
    print_hex(CSD[2]);
    print_hex(CSD[3]);

    // CMD7, SELECT_CARD 보내기
    mem32write(MMC_BASE + ARG1, RCA & 0xFFFF0000);
    mem32write(MMC_BASE + CMDTM, (7 << 24) | (0b11 << 16) | (1 << 19) | (1 << 20));

    while (((mem32read(MMC_BASE + INTERRUPT)) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    unsigned int CMD7 = mem32read(MMC_BASE + RESP0);

    print_c('C');
    print_c('M');
    print_c('D');
    print_c('7');
    print_c('\r');
    print_c('\n');

    print_hex(CMD7);

    // CMD13, SEND_STATUS
    mem32write(MMC_BASE + ARG1, RCA & 0xFFFF0000);
    mem32write(MMC_BASE + CMDTM, (13 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

    while (((mem32read(MMC_BASE + INTERRUPT)) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    unsigned int CMD13 = mem32read(MMC_BASE + RESP0);

    print_c('C');
    print_c('M');
    print_c('D');
    print_c('1');
    print_c('3');
    print_c('\r');
    print_c('\n');

    print_hex(CMD13);

    // CMD55, APP_CMD 보내기 | ACMD6을 위해
    mem32write(MMC_BASE + ARG1, RCA & 0xFFFF0000);
    mem32write(MMC_BASE + CMDTM, (55 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

    while (((mem32read(MMC_BASE + INTERRUPT)) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    // ACMD6, SET_BUS_WIDTH 보내기
    mem32write(MMC_BASE + ARG1, 0b10);
    mem32write(MMC_BASE + CMDTM, (6 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    // CONTROL0에서 BUS WIDTH를 4bit로
    unsigned int rCONTROL0 = mem32read(MMC_BASE + CONTROL0);
    rCONTROL0 = rCONTROL0 | (1 << 1);

    mem32write(MMC_BASE + CONTROL0, rCONTROL0);

    // 확인용 CMD13, SEND_STATUS
    mem32write(MMC_BASE + ARG1, RCA & 0xFFFF0000);
    mem32write(MMC_BASE + CMDTM, (13 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20));

    while (((mem32read(MMC_BASE + INTERRUPT)) & 1) == 0);

    mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

    unsigned int sCMD13 = mem32read(MMC_BASE + RESP0);

    print_c('C');
    print_c('M');
    print_c('D');
    print_c('1');
    print_c('3');
    print_c('\r');
    print_c('\n');

    print_hex(sCMD13);

    unsigned int* rDATAs = kmalloc(4 * 64);

    while (1) {
        // CMD6, SWITCH_FUNC / High Speed를 지원하는지 확인.
        mem32write(MMC_BASE + ARG1, 0x00FFFFF1); // 모든걸 반환하되, Check Mode
        mem32write(MMC_BASE + BLKSIZECNT, 64 | (1 << 16));
        mem32write(MMC_BASE + CMDTM, (6 << 24) | (0b10 << 16) | (1 << 19) | (1 << 20) | (1 << 21) | (1 << 4)); // DMA 설정 전이므로 DATA 레지스터로

        while (1) {
            unsigned int rint = mem32read(MMC_BASE + INTERRUPT);

            if ((rint & 1) == 1) {
                break;
            } else if ((rint & 0b10) == 2) {
                break;
            }
        }

        mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

        for (int i = 0; i < 64; i++) {
            rDATAs[i] = mem32read(MMC_BASE + DATA);

            Delay(150);
        }

        // Driver Strength -> Function Group 3
        // Bus Speed Mode -> Function Group 1
        // Current Limit -> Function Group 4

        if (rDATAs[0] != 0) {
            break;
        }
    }

    print_c('C');
    print_c('M');
    print_c('D');
    print_c('6');
    print_c('\r');
    print_c('\n');

    print_hex(rDATAs[0]);
    print_hex(rDATAs[63]);
}

unsigned int* mmc_read(unsigned int RCA, unsigned int Sector) {
    unsigned int* Block = kmalloc(512);

    print_c('B');

    // CMD17 단일
    mem32write(MMC_BASE + BLKSIZECNT, 512 | 1 << 16); // 블록 크기를 512bytes로
    mem32write(MMC_BASE + ARG1, Sector);
    
    mem32write(MMC_BASE + CMDTM, 17 << 24 | 1 << 1 | 1 << 4 | 0 << 5 | 2 << 16 | 1 << 19 | 1 << 20 | 1 << 21);
    while ((mem32read(MMC_BASE + INTERRUPT) & 1) == 0 || (mem32read(MMC_BASE + INTERRUPT) & 1 << 5) == 0) {
        if (((mem32read(MMC_BASE + INTERRUPT) >> 20) & 1) == 1 || ((mem32read(MMC_BASE + INTERRUPT) >> 21) & 1) == 1) {
            mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);
            
            mem32write(MMC_BASE + BLKSIZECNT, 512 | 1 << 16);
            mem32write(MMC_BASE + ARG1, Sector);
    
            mem32write(MMC_BASE + CMDTM, 17 << 24 | 1 << 1 | 1 << 4 | 0 << 5 | 2 << 16 | 1 << 19 | 1 << 20 | 1 << 21);
        }
    }
    print_c('C');

    if ((mem32read(MMC_BASE + INTERRUPT) >> 5 ) & 1 == 1) {
        mem32write(MMC_BASE + INTERRUPT, 0xFFFFFFFF);

        print_c('D');
        
        for (int i = 0; i < 128; i++) {
            Block[i] = mem32read(MMC_BASE + DATA);
        }
    } else {
        print_c('E');
    }

    return Block;
}