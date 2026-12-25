# DMA

Memory to Memory DMA 예시
```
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
```
