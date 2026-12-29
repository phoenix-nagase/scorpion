extern void (*volatile gSpuTransferCallback)(void);
extern int gSpuTransferState;
extern void setSpuDmaCallback(void (*)(void));
extern void spuTransferInterrupt(void);
extern volatile unsigned short *gSpuRegisters;
extern int gSpuDmaMode;
extern void spuDmaWrite(unsigned int, unsigned int), spuManualWrite(void *, unsigned int);

int closeSpuTransfer(int handle) {
    gSpuTransferCallback = 0;
    gSpuTransferState = 0;
    setSpuDmaCallback(0);
    return 1;
}

int openSpuTransfer(int mode, int channel) {
    setSpuDmaCallback(spuTransferInterrupt);
    return 3;
}

int writeSpuTransfer(void *buffer, int size) {
    gSpuRegisters[0xD5] &= ~0x30;
    if (gSpuDmaMode == 1) spuDmaWrite((unsigned int)buffer, size);
    else spuManualWrite(buffer, size);
    return size;
}
