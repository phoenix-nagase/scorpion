int multiplyQ12(int x, int y) {
    int product = x * y;
    __asm__("nop\n\tnop"); /* FAKE(asm): preserve both padding slots after mflo */
    if (product < 0) {
        product = -((-product) >> 12);
    } else {
        product >>= 12;
    }
    return product;
}
