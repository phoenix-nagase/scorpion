#include "gte_io.h"
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD3(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))

#define HOLD2(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))

int *gteApplyRotation(const int *v, int *dest, int *result) {
    /* FAKE(asm): pin SDK transfer and return registers */
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int *p __asm__("$6") = result;
    register int *ret __asm__("$2");

    x = v[0];
    y = v[1];
    GTE_WRITE(0, x);
    GTE_WRITE(1, y);
    GTE_RUN("mvmva 1, 0, 0, 3, 0");
    GTE_RESULT(dest);
    HOLD(p);
    ret = p;
    HOLD(ret);
    return ret;
}

int *TransMatrix(int *matrix, const int *translation) {
    /* FAKE(asm): pin SDK translation and return registers */
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");
    register int *p __asm__("$4") = matrix;
    register int *ret __asm__("$2");

    x = translation[0];
    y = translation[1];
    z = translation[2];
    HOLD3(x,y,z);
    p[5] = x;
    p[6] = y;
    p[7] = z;
    __asm__ volatile("# translation" ::: "memory"); /* FAKE(asm): commit before returning matrix */
    HOLD(p);
    ret = p;
    HOLD(ret);
    return ret;
}
