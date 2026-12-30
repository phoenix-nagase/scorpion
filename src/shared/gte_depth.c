#include "gte_io.h"

void gteColorDepth(const int *v, const void *color, int depth, void *out) {
    GTE_VECTOR(v);
    GTE_LOAD(6, color, 0);
    GTE_WRITE(8, depth);
    GTE_RUN("cdp");
    GTE_STORE(22, out, 0);
}

void gteColor(const int *v, const void *color, void *out) {
    GTE_VECTOR(v);
    GTE_LOAD(6, color, 0);
    GTE_RUN("cc");
    GTE_STORE(22, out, 0);
}

int gteClip(int a, int b, int c) {
    int result;
    GTE_WRITE(12, a);
    GTE_WRITE(14, c);
    GTE_WRITE(13, b);
    GTE_OP("nop");
    GTE_RUN("nclip");
    GTE_READ(24, result);
    return result;
}

int gteClipCurrent(void) {
    int result;
    GTE_OP("nclip");
    GTE_READ(24, result);
    return result;
}

int gteAverage3(int a, int b, int c) {
    int result;
    GTE_WRITE(17, a);
    GTE_WRITE(18, b);
    GTE_WRITE(19, c);
    GTE_RUN("avsz3");
    GTE_READ(7, result);
    return result;
}

int gteAverage3Current(void) {
    int result;
    GTE_OP("avsz3");
    GTE_READ(7, result);
    return result;
}

int gteAverage4(int a, int b, int c, int d) {
    int result;
    GTE_WRITE(16, a);
    GTE_WRITE(17, b);
    GTE_WRITE(18, c);
    GTE_WRITE(19, d);
    GTE_RUN("avsz4");
    GTE_READ(7, result);
    return result;
}

int gteAverage4Current(void) {
    int result;
    GTE_OP("avsz4");
    GTE_READ(7, result);
    return result;
}
