.global _start

.global main
.global start

.global irq_isr

.section .text
_start:
    // 인터럽트 설정
    // 인터럽트 비활성화
    cpsid if

    // VBAR 설정.
    ldr r0, =vba
    MCR p15, 0, r0, c12, c0, 0 

    // 인터럽트 기본 모드로 (High-Vector X)
    MRC p15, 0, r0, c1, c0, 0
    BIC r0, r0, #(1 << 13)
    BIC r0, r0, #(1 << 24)

    MCR p15, 0, r0, c1, c0, 0

    // Reset 헨들러
    // UND 부터
    CPS #0x1b
    LDR sp, =0x027FE000

    // SVC
    CPS #0x13
    LDR sp, =0x027FC000

    // ABT
    CPS #0x17
    LDR sp, =0x027FA000

    // IRQ
    CPS #0x12
    LDR sp, =0x027F8000

    CPS #0x11
    // FIQ
    LDR sp, =0x027F6000

    // 복귀
    CPS #0x1F

    // 스택 설정
    LDR sp, =0x02800000 // 커널 스택은 8KB로
    
    LDR r0, =0x0FFFC000 // 커널 영역
    LDR r1, =0x1FFFC000 // 유저 영역

    MCR p15, 0, r0, c2, c0, 0 // TRBR0에 커널 영역 등록
    MCR p15, 0, r1, c2, c0, 1 // TRBR1에 유저 영역 등록

    // TTBCR 얻고 N을 0으로 설정.
    MRC p15, 0, r0, c2, c0, 2 // TTBCR을 r0에
    AND r0, r0, #0xFFFFFFF8 // 앞 3비트 0으로 초기화
    ORR r0, r0, #0b011 // 2의 32-3 제곱인 512MB만 먹고 나머지는 유저 영역 주기.
    
    MCR p15, 0, r0, c2, c0, 2 // r0을 TTBCR에

    BL start

    LDR sp, =0x02800000

    PUSH {r0-r1}
    LDR r0, =0x0E200000
    LDR r1, =0x00020000
    STR r1, [r0, #0x1C]
    POP {r0-r1}

    BL main

loop:
    b loop

.balign 32
vba:
    ldr pc, [pc, #0x18]
    ldr pc, [pc, #0x18]
    ldr pc, [pc, #0x18]
    ldr pc, [pc, #0x18]
    ldr pc, [pc, #0x18]
    ldr pc, [pc, #0x18]
    ldr pc, [pc, #0x18]
    ldr pc, [pc, #0x18]

.word base_reset_handler // Reset
.word base_ui_handler // Undefined
.word base_svc_handler // SVC
.word base_pa_handler // Prefetch Abort
.word base_da_handler // Data Abort
.word 0 // 예약됨
.word base_irq_handler
.word base_fiq_handler

// 0
base_reset_handler:

// 4
base_ui_handler:
    PUSH {r0-r1}
    LDR r0, =0x0E200000
    LDR r1, =0x00020000
    STR r1, [r0, #0x1C]
    POP {r0-r1}

    MOVS PC, r14
// 8
base_svc_handler:
    PUSH {r0-r1}
    LDR r0, =0x0E200000
    LDR r1, =0x00020000
    STR r1, [r0, #0x1C]
    POP {r0-r1}

    MOVS PC, r14
// c
base_pa_handler:
    PUSH {r0-r1}
    LDR r0, =0x0E200000
    LDR r1, =0x00020000
    STR r1, [r0, #0x1C]
    POP {r0-r1}

    SUBS PC, r14, #4 
// 10
base_da_handler:
    PUSH {r0-r1}
    LDR r0, =0x0E200000
    LDR r1, =0x00020000
    STR r1, [r0, #0x1C]
    POP {r0-r1}

    SUBS PC, r14, #8
// 14는 예약됨.
// 18
base_irq_handler:
    // C언어 함수를 사용하므로, C언어 함수에서 사용하는 레지스터 r0-r3, r12
    PUSH {r0-r3, r12, lr}

    bl irq_isr

    POP {r0-r3, r12, lr}
    SUBS PC, r14, #4
// 1c
base_fiq_handler:
    PUSH {r0-r1}
    LDR r0, =0x0E200000
    LDR r1, =0x00020000
    STR r1, [r0, #0x1C]
    POP {r0-r1}

    SUBS PC, r14, #4

.section .data
.word 