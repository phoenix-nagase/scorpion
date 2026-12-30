#include "gte_io.h"

typedef union {
    struct {
        int xy;
        short z;
    } packed;
    short component[4];
} AccumVector;

/* These adds trap on overflow in the original loop. */
#define ADD(dst, value) __asm__ volatile("add %0, %0, %1" : "=r"(dst) : "r"(value), "0"(dst))
#define NEXT(ptr) __asm__ volatile("addi %0, %0, 8" : "=r"(ptr) : "0"(ptr))
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD2(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))

void gteAccumulate(AccumVector *dest, const AccumVector *source, int count, int factor) {
    /* FAKE(asm): keep the running pointers and packed elements in SDK registers */
    register AccumVector *dst __asm__("$4") = dest;
    register const AccumVector *src __asm__("$5") = source;
    register unsigned limit __asm__("$6") = count;
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");
    register int dx __asm__("$2");
    register int dy __asm__("$3");
    register int dz __asm__("$7");

    limit <<= 3;
    ADD(limit, src);
    GTE_WRITE(8, factor);
    do {
        x = src->packed.xy;
        z = src->packed.z;
        HOLD2(x,z);
        y = x >> 16; HOLD(y);
        x &= 0xffff;
        GTE_WRITE(9, x);
        GTE_WRITE(10, y);
        GTE_WRITE(11, z);
        GTE_RUN("nop\n\tgpf 1");
        dx = dst->packed.xy;
        dz = dst->packed.z;
        HOLD2(dx,dz);
        dy = dx >> 16; HOLD(dy);
        dx &= 0xffff; HOLD(dx);
        NEXT(src);
        GTE_READ(9, x);
        GTE_READ(10, y);
        GTE_READ(11, z);
        ADD(dx, x);
        ADD(dy, y);
        ADD(dz, z);
        dst->component[0] = dx;
        dst->component[1] = dy;
        dst->component[2] = dz;
        NEXT(dst);
    } while ((unsigned)src != limit);
}
