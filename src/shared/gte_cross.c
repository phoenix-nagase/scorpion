#include "gte_io.h"

void gsCrossProduct(const int *a, const int *b, int *out) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int r __asm__("$13");
    register int s __asm__("$14");
    register int t __asm__("$15");
    /* FAKE(asm): preserve the SDK transfer registers */
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");
    GTE_STATUS(0, r);
    GTE_STATUS(2, s);
    GTE_STATUS(4, t);
    x = a[0];
    y = a[1];
    z = a[2];
    GTE_CONTROL(0, x);
    GTE_CONTROL(2, y);
    GTE_CONTROL(4, z);
    GTE_LOAD(11, b, 8);
    GTE_LOAD(9, b, 0);
    GTE_LOAD(10, b, 4);
    GTE_RUN("op 1");
    GTE_MAC(out);
    GTE_CONTROL(0, r);
    GTE_CONTROL(2, s);
    GTE_CONTROL(4, t);
}

void gteCrossRaw(const int *a, const int *b, int *out) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int r __asm__("$13");
    register int s __asm__("$14");
    register int t __asm__("$15");
    /* FAKE(asm): preserve the SDK transfer registers */
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");
    GTE_STATUS(0, r);
    GTE_STATUS(2, s);
    GTE_STATUS(4, t);
    x = a[0];
    y = a[1];
    z = a[2];
    GTE_CONTROL(0, x);
    GTE_CONTROL(2, y);
    GTE_CONTROL(4, z);
    GTE_LOAD(11, b, 8);
    GTE_LOAD(9, b, 0);
    GTE_LOAD(10, b, 4);
    GTE_RUN("op 0");
    GTE_MAC(out);
    GTE_CONTROL(0, r);
    GTE_CONTROL(2, s);
    GTE_CONTROL(4, t);
}
