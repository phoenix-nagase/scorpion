extern volatile unsigned short *gSpuRegisters;
extern void cdSetInterrupt(int, void (*)(void));
extern void InterruptCallback(int, void (*)(void));

int writeSpuRegister(unsigned int offset, unsigned short value) {
    gSpuRegisters[offset] = value;
    return 0;
}

unsigned short readSpuRegister(unsigned int offset) {
    return gSpuRegisters[offset];
}

void setSpuDmaCallback(void (*callback)(void)) {
    cdSetInterrupt(4, callback);
}

void setSpuIrqCallback(void (*callback)(void)) {
    InterruptCallback(9, callback);
}
