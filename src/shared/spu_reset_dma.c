extern volatile unsigned short *gSpuRegisters;

int resetSpuDma(void) {
    volatile int counter[2];
    /* FAKE(asm): keep the control word in the first argument register. */
    register unsigned mode __asm__("$4") = gSpuRegisters[0xd5];
    gSpuRegisters[0xd5] = mode & 0x7fcf;
    counter[1] = 13;
    counter[0] = 0;
    while (counter[0] < 240) {
        counter[1] *= 3;
        counter[0]++;
    }
    /* FAKE(asm): restore the control word only after the wait. */
    __asm__("" : "=r"(mode) : "0"(mode) : "memory");
    gSpuRegisters[0xd5] = mode & 0xffcf;
    return 0;
}
