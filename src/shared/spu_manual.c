extern volatile unsigned short *gSpuRegisters;
extern unsigned short gSpuTransferAddress;
extern int gSpuTimeout;
extern char gSpuWriteFormat[], gSpuWriteBusyFormat[], gSpuWriteTimeoutFormat[];
extern int bootPrintf(const char *, ...);

void spuManualWrite(void *buffer, unsigned int bytes) {
    volatile int i;
    unsigned short ctrl;
    volatile unsigned int delay;
    int chunk, j;
    unsigned short *source = buffer;
    unsigned short status = gSpuRegisters[0xD7] & 0x7FF;
    gSpuRegisters[0xD3] = gSpuTransferAddress;
    delay = 13;
    for (i = 0; i < 240; i++) delay *= 3;
    while (bytes) {
        chunk = bytes > 64 ? 64 : bytes;
        for (j = 0; j < chunk; j += 2) gSpuRegisters[0xD4] = *source++;
        ctrl = gSpuRegisters[0xD5];
        ctrl &= ~0x30;
        ctrl |= 0x10;
        gSpuRegisters[0xD5] = ctrl;
        delay = 13;
        for (i = 0; i < 240; i++) delay *= 3;
        gSpuTimeout = 0;
        while (gSpuRegisters[0xD7] & 0x400) {
            if (++gSpuTimeout > 5000) {
                bootPrintf(gSpuWriteFormat, gSpuWriteBusyFormat);
                break;
            }
        }
        delay = 13;
        for (i = 0; i < 240; i++) delay *= 3;
        delay = 13;
        for (i = 0; i < 240; i++) delay *= 3;
        bytes -= chunk;
    }
    ctrl = gSpuRegisters[0xD5];
    ctrl &= ~0x30;
    gSpuRegisters[0xD5] = ctrl;
    gSpuTimeout = 0;
    while ((gSpuRegisters[0xD7] & 0x7FF) != status) {
        if (++gSpuTimeout > 5000) {
            bootPrintf(gSpuWriteFormat, gSpuWriteTimeoutFormat);
            break;
        }
    }
}
