extern volatile unsigned short *gSpuRegisters;
extern unsigned int gSpuReading;
extern void (*volatile gSpuTransferCallback)(void);
extern void beginSpuDmaRead(unsigned int, unsigned int);
extern int DeliverEvent(unsigned int, int);

unsigned int readSpuTransfer(unsigned int destination, unsigned int size) {
    beginSpuDmaRead(destination, size);
    return size;
}

void spuTransferInterrupt(void) {
    volatile int i;
    volatile unsigned int delay;
    if (!gSpuReading) {
        delay = 13;
        for (i = 0; i < 240; i++) delay *= 3;
        delay = 13;
        for (i = 0; i < 240; i++) delay *= 3;
    }
    gSpuRegisters[0xD5] &= ~0x30;
    if (gSpuTransferCallback) gSpuTransferCallback();
    else DeliverEvent(0xF0000009, 0x20);
}
