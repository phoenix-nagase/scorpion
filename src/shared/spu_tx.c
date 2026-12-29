extern volatile unsigned short *gSpuRegisters;
extern volatile unsigned int *gSpuDmaAddress, *gSpuDmaBlock, *gSpuDmaControl;
extern volatile unsigned int *gSpuDmaPriority, *gSpuDmaInterrupt, *gSpuDelay;
extern unsigned short gSpuTransferAddress;
extern unsigned int gSpuBuffer, gSpuByteCount, gSpuBlockCount, gSpuReading;

void spuDmaWrite(unsigned int source, unsigned int bytes) {
    volatile int i;
    volatile unsigned int delay;
    gSpuRegisters[0xD3] = gSpuTransferAddress;
    delay = 13;
    for (i = 0; i < 240; i++) delay *= 3;
    delay = 13;
    for (i = 0; i < 240; i++) delay *= 3;
    gSpuRegisters[0xD5] = (gSpuRegisters[0xD5] & ~0x30) | 0x20;
    delay = 13;
    for (i = 0; i < 240; i++) delay *= 3;
    delay = 13;
    for (i = 0; i < 240; i++) delay *= 3;
    *gSpuDelay = (*gSpuDelay & 0xF0FFFFFF) | 0x20000000;
    gSpuBuffer = source;
    gSpuByteCount = bytes;
    gSpuBlockCount = (bytes >> 6) + ((bytes & 63) != 0);
    *gSpuDmaInterrupt |= 0x900000;
    *gSpuDmaPriority |= 0x80000;
    *gSpuDmaAddress = gSpuBuffer;
    *gSpuDmaBlock = (gSpuBlockCount << 16) | 16;
    gSpuReading = 0;
    *gSpuDmaControl = 0x1000201;
}
