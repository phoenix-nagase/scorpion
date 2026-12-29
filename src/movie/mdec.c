#include "types.h"

extern volatile u32 *gMdecControl, *gMdecCommand, *gMdecPriority;
extern volatile u32 *gMdecInControl, *gMdecOutControl;
extern volatile u32 *gMdecInBlocks, *gMdecOutBlocks;
extern u32 *volatile *gMdecInAddress, *volatile *gMdecOutAddress;
extern u32 gMdecQuantTable[], gMdecScaleTable[];
void mdecExit(void);
void bootPrintf(char *, ...);
void startMdecInput(u32 *, unsigned);
int waitMdecInput(); /* PROTO: DMA starts omit the unused sync argument. */
int waitMdecOutput(); /* PROTO: DMA starts omit the unused sync argument. */
int reportMdecTimeout(char *);

void resetMdec(int mode) {
    switch (mode) {
    case 0:
        *gMdecControl = 0x80000000;
        *gMdecInControl = 0;
        *gMdecOutControl = 0;
        *gMdecControl = 0x60000000;
        startMdecInput(gMdecQuantTable, 32);
        startMdecInput(gMdecScaleTable, 32);
        break;
    case 1:
        *gMdecControl = 0x80000000;
        *gMdecInControl = 0;
        *gMdecOutControl = 0;
        {
            u32 value = *gMdecOutControl;
            volatile u32 *control = gMdecControl;
            /* FAKE(asm): preserve the DMA read delay before restarting the decoder. */
            __asm__ volatile("nop" : : "r"(value), "r"(control));
            *control = 0x60000000;
        }
        break;
    default:
        bootPrintf("MDEC_rest:bad option(%d)\n", mode);
        mdecExit();
    }
}

void startMdecInput(u32 *buf, unsigned size) {
    waitMdecInput();
    *gMdecPriority |= 0x88;
    *gMdecInAddress = buf + 1;
    *gMdecInBlocks = ((size >> 5) << 16) | 32;
    *gMdecCommand = *buf;
    *gMdecInControl = 0x1000201;
}

void startMdecOutput(u32 *buf, unsigned size) {
    waitMdecOutput();
    *gMdecPriority |= 0x88;
    *gMdecOutControl = 0;
    *gMdecOutAddress = buf;
    *gMdecOutBlocks = ((size >> 5) << 16) | 32;
    *gMdecOutControl = 0x1000200;
}

int waitMdecInput(int mode) {
    volatile int timeout = 0x100000;

    while (*gMdecInControl & 0x1000000) {
        if (--timeout == -1) {
            reportMdecTimeout("MDEC_in_sync");
            return -1;
        }
    }
    return 0;
}

int waitMdecOutput(int mode) {
    volatile int timeout = 0x100000;

    while (*gMdecOutControl & 0x1000000) {
        if (--timeout == -1) {
            reportMdecTimeout("MDEC_out_sync");
            return -1;
        }
    }
    return 0;
}

int reportMdecTimeout(char *name) {
    u32 status;
    /* FAKE(asm): reserve the return register through the DMA read. */
    register int result __asm__("$2");
    char *dma = "\t DMA=(%d,%d), ADDR=(0x%08x->0x%08x)\n";
    char *fifo = "\t FIFO=(%d,%d),BUSY=%d,DREQ=(%d,%d),RGB24=%d,STP=%d\n";

    bootPrintf("%s timeout:\n", name);
    status = *gMdecControl;
    bootPrintf(dma, *gMdecInControl >> 24 & 1, *gMdecOutControl >> 24 & 1, *gMdecInAddress, *gMdecOutAddress);
    bootPrintf(fifo, ~status >> 31, status >> 30 & 1, status >> 29 & 1, status >> 28 & 1,
               status >> 27 & 1, status >> 25 & 1, status >> 23 & 1);
    *gMdecControl = 0x80000000;
    *gMdecInControl = 0;
    *gMdecOutControl = 0;
    /* FAKE(asm): finish stopping DMA before setting the return code. */
    __asm__ volatile("" : : : "memory");
    result = 0;
    /* FAKE(asm): schedule the return code before the status read. */
    __asm__("" : "=r"(result) : "0"(result));
    {
        u32 value = *gMdecOutControl;
        volatile u32 *control = gMdecControl;
        /* FAKE(asm): preserve the DMA read delay before restarting the decoder. */
        __asm__ volatile("nop" : : "r"(value), "r"(control));
        *control = 0x60000000;
    }
    return result;
}
