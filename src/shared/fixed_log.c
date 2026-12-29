extern int gLogSteps[];
extern int gLogTwo;
extern int countLeadingBits(int);

int normalizedLogQ12(int input) {
    int x[8], y[8];
    int i, next;
    x[0] = input;
    y[0] = 0;
    for (i = 1; i < 7; i++) {
        next = x[i-1] + (x[i-1] >> i);
        if (next >= 4096) {
            x[i] = x[i-1];
            y[i] = y[i-1];
        } else {
            x[i] = next;
            y[i] = y[i-1] - gLogSteps[i-1];
        }
    }
    return x[6] - 4096 + y[6];
}

int logQ12(int value) {
    int shift = 20 - countLeadingBits(value);
    if (shift >= 0) {
        value >>= shift;
    } else {
        value <<= -shift;
    }
    return normalizedLogQ12(value) + shift * gLogTwo;
}
