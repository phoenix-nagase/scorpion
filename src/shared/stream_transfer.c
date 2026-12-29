typedef volatile unsigned DmaRegister;

extern volatile unsigned *gStreamDmaInterrupt, *gStreamDmaPriority;
extern char gStreamDmaTimeoutFormat[];
extern int bootPrintf(const char *, ...);

void runStreamDma(int channel, unsigned address, unsigned blocks, unsigned size,
                  unsigned command, int irq, unsigned mask) {
    volatile unsigned scratch;
    volatile unsigned *reg;
    int i = 0;
    unsigned bits, shift;
    for (; *(DmaRegister *)(0x1f801088 + (channel << 4)) & 0x1000000; i++) {
        if (i == 0x10000) {
            bootPrintf(gStreamDmaTimeoutFormat, *(DmaRegister *)(0x1f801088 + (channel << 4)));
            break;
        }
    }
    if (irq == 1) {
        irq = 0x10000;
        irq <<= channel;
        mask <<= channel;
        irq |= mask;
        shift = *gStreamDmaInterrupt;
        shift &= 0xffffff;
        shift |= irq;
        *gStreamDmaInterrupt = shift;
        scratch = *gStreamDmaInterrupt;
    } else {
        irq = 1 << (channel + 16);
        shift = *gStreamDmaInterrupt;
        shift &= 0xffffff;
        shift &= ~irq;
        *gStreamDmaInterrupt = shift;
        scratch = *gStreamDmaInterrupt;
    }
    shift = channel << 2;
    shift += 3;
    bits = 1;
    bits <<= shift;
    reg = (DmaRegister *)(0x1f801080 + (channel << 4));
    shift = *gStreamDmaPriority;
    shift |= bits;
    *gStreamDmaPriority = shift;
    *reg++ = address;
    *reg++ = (blocks << 16) | size;
    *reg = command;
    scratch = *reg;
}
