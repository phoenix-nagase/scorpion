extern int gSpuTransferMode, gSpuHandle, gSpuTransferDone;
extern void (*volatile gSpuTransferCallback)(void);
extern void spuControl(int, int, void *);
extern int writeSpuTransfer(void *, int);

unsigned int SpuSetTransferStartAddr(unsigned int address) {
    if (address > 0x7FFF8) return 0;
    if (address & 7) address = (address + 8) & ~7;
    spuControl(gSpuHandle, 0x2B, &address);
    return address;
}

unsigned int SpuWrite(void *src, unsigned int size) {
    if (size > 0x7F000) size = 0x7F000;
    writeSpuTransfer(src, size);
    if (!gSpuTransferCallback) gSpuTransferDone = 0;
    return size;
}
