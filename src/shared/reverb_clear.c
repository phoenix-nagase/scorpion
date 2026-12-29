extern unsigned short *gSpuClearRegisters;
extern unsigned char gSpuClearBuffer[];
extern int gSpuDefaultParam[], gSpuEvent, gSpuHandle;
extern void (*volatile gSpuTransferCallback)(void);
extern int spuControl(int, int, void *), spuHasBlockAtOffset(int);
extern void writeSpuTransfer(void *, unsigned), waitSpuEvent(int);

int clearReverbArea(unsigned mode) {
    void (*volatile callback)(void) = 0;
    int saved, dma, address;
    int shift, more;
    /* FAKE(asm): preserve register choice and access order. */
    register int restore __asm__("$19") = 0;
    unsigned length, chunk;
    shift = (gSpuClearRegisters[214] & 14) >> 1;
    shift++;
    if (mode >= 10 || spuHasBlockAtOffset(gSpuDefaultParam[mode])) return -1;
    if (mode == 0) {
        length = 16 << shift;
        address = 0xfff0 << shift;
    } else {
        length = (0x10000 - gSpuDefaultParam[mode]) << shift;
        address = gSpuDefaultParam[mode] << shift;
    }
    spuControl(gSpuHandle, 0x2f, &saved);
    if (saved == 0) {
        /* FAKE(asm): preserve register choice and access order. */
        register int op __asm__("$5") = 0x2e;
        /* FAKE(asm): preserve register choice and access order. */
        register int *arg __asm__("$6") = &dma;
        /* FAKE(asm): preserve register choice and access order. */
        __asm__ volatile("# mode" : "=r"(arg), "=r"(op) : "0"(arg), "1"(op));
        dma = 1;
        restore = 1;
        spuControl(gSpuHandle, op, arg);
    }
    more = 1;
    if (gSpuTransferCallback) {
        callback = gSpuTransferCallback;
        gSpuTransferCallback = 0;
    }
    do {
        if (length > 1024) chunk = 1024;
        else {
            chunk = length;
            more = 0;
        }
        spuControl(gSpuHandle, 0x2b, &address);
        writeSpuTransfer(gSpuClearBuffer, chunk);
        waitSpuEvent(gSpuEvent);
        length -= 1024;
        address += 1024;
    } while (more);
    if (restore) spuControl(gSpuHandle, 0x2e, &saved);
    if (callback) gSpuTransferCallback = callback;
    return 0;
}
