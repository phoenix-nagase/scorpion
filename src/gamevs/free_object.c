extern int gObjectActive[], gObjects[];

int findFreeObject(void) {
    register int i __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int factor __asm__("$3"); /* FAKE(asm): preserve register allocation */

    for (i = 0; i < 63; i++) {
        value = i * 7;
        factor = value * 7;
        factor <<= 3;
        if (!*(int *)((char *)gObjectActive + factor))
            break;
    }
    if (i < 63) {
        factor = i * 7;
        value = factor * 7;
        value <<= 3;
        *(int *)((char *)gObjects + value + 0x10C) = 0;
        value = i;
    } else {
        value = -1;
    }
    return value;
}
