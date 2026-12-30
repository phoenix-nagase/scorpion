#include "gte_io.h"

void gteReadTransform(int *matrix) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int a __asm__("$8");
    register int b __asm__("$9");
    register int c __asm__("$10");
    register int d __asm__("$11");
    register int e __asm__("$12");
    GTE_STATUS(0, a);
    GTE_STATUS(1, b);
    GTE_STATUS(2, c);
    GTE_STATUS(3, d);
    GTE_STATUS(4, e);
    matrix[0] = a;
    matrix[1] = b;
    matrix[2] = c;
    matrix[3] = d;
    matrix[4] = e;
    GTE_STATUS(5, a);
    GTE_STATUS(6, b);
    GTE_STATUS(7, c);
    matrix[5] = a;
    matrix[6] = b;
    matrix[7] = c;
    __asm__ volatile("# output" ::: "memory"); /* FAKE(asm): complete stores before returning */
}

void gteReadLight(int *matrix) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int a __asm__("$8");
    register int b __asm__("$9");
    register int c __asm__("$10");
    register int d __asm__("$11");
    register int e __asm__("$12");
    GTE_STATUS(8, a);
    GTE_STATUS(9, b);
    GTE_STATUS(10, c);
    GTE_STATUS(11, d);
    GTE_STATUS(12, e);
    matrix[0] = a;
    matrix[1] = b;
    matrix[2] = c;
    matrix[3] = d;
    matrix[4] = e;
    GTE_STATUS(13, a);
    GTE_STATUS(14, b);
    GTE_STATUS(15, c);
    matrix[5] = a;
    matrix[6] = b;
    matrix[7] = c;
    __asm__ volatile("# output" ::: "memory"); /* FAKE(asm): complete stores before returning */
}

void gteReadColor(int *matrix) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register int a __asm__("$8");
    register int b __asm__("$9");
    register int c __asm__("$10");
    register int d __asm__("$11");
    register int e __asm__("$12");
    GTE_STATUS(16, a);
    GTE_STATUS(17, b);
    GTE_STATUS(18, c);
    GTE_STATUS(19, d);
    GTE_STATUS(20, e);
    matrix[0] = a;
    matrix[1] = b;
    matrix[2] = c;
    matrix[3] = d;
    matrix[4] = e;
    GTE_STATUS(21, a);
    GTE_STATUS(22, b);
    GTE_STATUS(23, c);
    matrix[5] = a;
    matrix[6] = b;
    matrix[7] = c;
    __asm__ volatile("# output" ::: "memory"); /* FAKE(asm): complete stores before returning */
}
