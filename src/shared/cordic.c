int normalizedSqrtQ12(int input) {
    int x[8], y[8], i;
    x[1] = input + 0x5D50AD;
    y[1] = input - 0x5D50AD;
    for (i = 1; i < 7; i++) {
        if (i != 4) {
            if (y[i] >= 0) {
                x[i+1] = x[i] - (y[i] >> i);
                y[i+1] = y[i] - (x[i] >> i);
            } else {
                x[i+1] = x[i] + (y[i] >> i);
                y[i+1] = y[i] + (x[i] >> i);
            }
        } else {
            /* FAKE(asm): the repeated fourth iteration keeps the old and new pairs in separate registers */
            register int oldY __asm__("$4") = y[4];
            register int oldX __asm__("$3");
            int nextX;
            int nextY;
            register int delta __asm__("$2"); /* FAKE(asm): retain the shift result in v0 */
            __asm__("" : : "r"(oldY)); /* FAKE(asm): retain Y over the sign test */
            if (oldY >= 0) {
                delta = oldY >> 4;
                __asm__("" : : "r"(delta)); /* FAKE(asm): preserve the sign test delay slot */
                oldX = x[4];
                nextX = oldX - delta;
                delta = oldX >> 4;
                __asm__("" : : "r"(nextX), "r"(delta)); /* FAKE(asm): keep the old X shift live */
                nextY = oldY - delta;
                __asm__("" : : "r"(nextY) : "$4"); /* FAKE(asm): release old Y before the second iteration */
                x[4] = nextX;
                y[4] = nextY;
                if (nextY >= 0) {
                    x[5] = x[4] - (y[4] >> 4);
                    y[5] = y[4] - (x[4] >> 4);
                } else {
                    x[5] = x[4] + (y[4] >> 4);
                    y[5] = y[4] + (x[4] >> 4);
                }
            } else {
                delta = oldY >> 4;
                __asm__("" : : "r"(delta)); /* FAKE(asm): preserve the sign test delay slot */
                oldX = x[4];
                nextX = delta + oldX;
                delta = oldX >> 4;
                __asm__("" : : "r"(nextX), "r"(delta)); /* FAKE(asm): keep the old X shift live */
                nextY = delta + oldY;
                __asm__("" : : "r"(nextY) : "$4"); /* FAKE(asm): release old Y before the second iteration */
                x[4] = nextX;
                y[4] = nextY;
                if (nextY >= 0) {
                    x[5] = x[4] - (y[4] >> 4);
                    y[5] = y[4] - (x[4] >> 4);
                } else {
                    x[5] = x[4] + (y[4] >> 4);
                    y[5] = y[4] + (x[4] >> 4);
                }
            }
        }
    }
    return x[7];
}
