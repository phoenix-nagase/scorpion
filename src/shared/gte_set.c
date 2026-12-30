#include "gte_io.h"

void gsLoadRotation(const int *matrix) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int a __asm__("$8");
    register int b __asm__("$9");
    register int c __asm__("$10");
    register int d __asm__("$11");
    register int e __asm__("$12");
    a = matrix[0];
    b = matrix[1];
    c = matrix[2];
    d = matrix[3];
    e = matrix[4];
    GTE_CONTROL(0, a);
    GTE_CONTROL(1, b);
    GTE_CONTROL(2, c);
    GTE_CONTROL(3, d);
    GTE_CONTROL(4, e);
}

void gsSetLightMatrix(const int *matrix) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int a __asm__("$8");
    register int b __asm__("$9");
    register int c __asm__("$10");
    register int d __asm__("$11");
    register int e __asm__("$12");
    a = matrix[0];
    b = matrix[1];
    c = matrix[2];
    d = matrix[3];
    e = matrix[4];
    GTE_CONTROL(8, a);
    GTE_CONTROL(9, b);
    GTE_CONTROL(10, c);
    GTE_CONTROL(11, d);
    GTE_CONTROL(12, e);
}

void gsLoadColorMatrix(const int *matrix) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int a __asm__("$8");
    register int b __asm__("$9");
    register int c __asm__("$10");
    register int d __asm__("$11");
    register int e __asm__("$12");
    a = matrix[0];
    b = matrix[1];
    c = matrix[2];
    d = matrix[3];
    e = matrix[4];
    GTE_CONTROL(16, a);
    GTE_CONTROL(17, b);
    GTE_CONTROL(18, c);
    GTE_CONTROL(19, d);
    GTE_CONTROL(20, e);
}

void SetTransMatrix(const int *matrix) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int a __asm__("$8");
    register int b __asm__("$9");
    register int c __asm__("$10");
    a = matrix[5];
    b = matrix[6];
    c = matrix[7];
    GTE_CONTROL(5, a);
    GTE_CONTROL(6, b);
    GTE_CONTROL(7, c);
}
