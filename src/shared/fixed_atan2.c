extern short gAtanRatio[];

int ratan2(int y, int x) {
    int negativeX = 0, negativeY = 0;
    int angle;
    if (x < 0) {
        negativeX = 1;
        x = -x;
    }
    if (y < 0) {
        negativeY = 1;
        y = -y;
    }
    if (!x && !y)
        return 0;
    if (y < x) {
        if (y & 0x7FE00000)
            y = y / (x >> 10);
        else
            y = (y << 10) / x;
        angle = gAtanRatio[y];
    } else {
        if (x & 0x7FE00000)
            y = x / (y >> 10);
        else
            y = (x << 10) / y;
        angle = 1024 - gAtanRatio[y];
    }
    if (negativeX)
        angle = 2048 - angle;
    if (negativeY)
        angle = -angle;
    return angle;
}
