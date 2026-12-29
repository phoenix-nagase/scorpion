extern int gAtanSteps[];

int atanQ12(int input) {
    int x[14], y[14], z[14], i;
    x[0] = 4096;
    y[0] = input;
    z[0] = 0;
    for (i = 0; i < 12; i++) {
        if (y[i] < 0) {
            x[i+1] = x[i] - (y[i] >> i);
            y[i+1] = y[i] + (x[i] >> i);
            z[i+1] = z[i] - gAtanSteps[i];
        } else {
            x[i+1] = x[i] + (y[i] >> i);
            y[i+1] = y[i] - (x[i] >> i);
            z[i+1] = z[i] + gAtanSteps[i];
        }
    }
    return z[12];
}
