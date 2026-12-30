#include "gte_io.h"
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD3(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))

#define HOLD2(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))


/* The SDK pipelines loads between the unsigned product and the read of LO. */
#define MULT(a,b) __asm__ volatile("multu %0, %1" : : "r"(a), "r"(b) : "hi", "lo")
#define LOW(a) __asm__ volatile("mflo %0" : "=r"(a))
#define SCALE_PAIR(i,first,second,preload,finish) \
    lo = pair & 0xffff; \
    HOLD(lo); \
    lo = (short)lo; \
    MULT(lo, first); \
    preload; \
    hi = pair >> 16; \
    HOLD(hi); \
    finish; \
    pair = m[(i)+1]; \
    HOLD(pair); \
    RETURN_PTR(i); \
    LOW(lo); \
    lo = (lo >> 12) & 0xffff; \
    HOLD(lo); \
    MULT(hi, second); \
    LOW(hi); \
    hi = (hi >> 12) << 16; \
    HOLD(hi); \
    lo |= hi; \
    HOLD(lo); \
    m[i] = lo; \
    __asm__ volatile("# pair" ::: "memory")

#define RETURN_PTR(i) if ((i) == 0) { HOLD(m); ret = m; HOLD(ret); }

int *gteScaleColumns(int *matrix, const int *scale) {
    /* FAKE(asm): pin packed elements and scale factors for the SDK multiply pipeline */
    register int *m __asm__("$4") = matrix;
    register int *ret __asm__("$2");
    register int pair __asm__("$8");
    register int lo __asm__("$9");
    register int hi __asm__("$10");
    register int x __asm__("$11");
    register int y __asm__("$12");
    register int z __asm__("$13");

    pair = m[0];
    x = scale[0];
    HOLD2(pair,x);
    SCALE_PAIR(0, x, y, y = scale[1]; HOLD(y), z = scale[2]; HOLD(z));
    SCALE_PAIR(1, z, x, (void)0, (void)0);
    SCALE_PAIR(2, y, z, (void)0, (void)0);
    SCALE_PAIR(3, x, y, (void)0, (void)0);
    lo = pair & 0xffff;
    HOLD(lo);
    lo = (short)lo;
    MULT(lo, z);
    LOW(lo);
    m[4] = lo >> 12;
    return ret;
}

int *gteScaleRows(int *matrix, const int *scale) {
    /* FAKE(asm): pin packed elements and scale factors for the SDK multiply pipeline */
    register int *m __asm__("$4") = matrix;
    register int *ret __asm__("$2");
    register int pair __asm__("$8");
    register int lo __asm__("$9");
    register int hi __asm__("$10");
    register int x __asm__("$11");
    register int y __asm__("$12");
    register int z __asm__("$13");

    pair = m[0];
    x = scale[0];
    HOLD2(pair,x);
    SCALE_PAIR(0, x, x, (void)0, y = scale[1]; HOLD(y); z = scale[2]; HOLD(z));
    SCALE_PAIR(1, x, y, (void)0, (void)0);
    SCALE_PAIR(2, y, y, (void)0, (void)0);
    SCALE_PAIR(3, z, z, (void)0, (void)0);
    lo = pair & 0xffff;
    HOLD(lo);
    lo = (short)lo;
    MULT(lo, z);
    LOW(lo);
    m[4] = lo >> 12;
    return ret;
}
