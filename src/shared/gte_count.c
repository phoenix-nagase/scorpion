#include "gte_io.h"

int countLeadingBits(int x) {
    int bits;
    GTE_WRITE(30, x);
    GTE_RUN("nop");
    GTE_READ(31, bits);
    return bits;
}
