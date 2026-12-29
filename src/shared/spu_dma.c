extern volatile unsigned short *gSpuRegisters;
extern volatile unsigned int *gSpuDmaAddress, *gSpuDmaBlock, *gSpuDmaControl;
extern volatile unsigned int *gSpuDmaPriority, *gSpuDmaInterrupt, *gSpuDelay;
extern unsigned short gSpuTransferAddress;
extern unsigned int gSpuBuffer, gSpuByteCount, gSpuBlockCount, gSpuReading;

void beginSpuDmaRead(unsigned int destination, unsigned int bytes) {
    unsigned short ctrl = gSpuRegisters[0xD5];
    ctrl &= ~0x30;
    gSpuRegisters[0xD5] = ctrl;
    gSpuRegisters[0xD3] = gSpuTransferAddress;
    ctrl = gSpuRegisters[0xD5];
    ctrl |= 0x30;
    gSpuRegisters[0xD5] = ctrl;
    *gSpuDelay = (*gSpuDelay & 0xF0FFFFFF) | 0x22000000;
    gSpuByteCount = bytes;
    gSpuBuffer = destination;
    gSpuBlockCount = (bytes >> 6) + ((bytes & 63) != 0);
    *gSpuDmaInterrupt |= 0x900000;
    *gSpuDmaPriority |= 0x80000;
    *gSpuDmaAddress = gSpuBuffer;
    *gSpuDmaBlock = (gSpuBlockCount << 16) | 16;
    gSpuReading = 1;
    *gSpuDmaControl = 0x1000200;
}

void readSpuBlocks(unsigned int destination, unsigned short source, unsigned int blocks) {
    gSpuRegisters[0xD3] = source;
    gSpuRegisters[0xD5] |= 0x30;
    *gSpuDelay = (*gSpuDelay & 0xF0FFFFFF) | 0x22000000;
    *gSpuDmaInterrupt |= 0x900000;
    *gSpuDmaPriority |= 0x80000;
    *gSpuDmaAddress = destination;
    *gSpuDmaBlock = (blocks << 16) | 16;
    gSpuReading = 1;
    *gSpuDmaControl = 0x1000200;
}
