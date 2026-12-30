#include "gte_io.h"
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD3(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))

#define HOLD2(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define FINISH() __asm__ volatile("# stores" ::: "memory")

typedef struct {
    int xy;
    short z;
} PackedVector;

#define UNPACK(v) \
    x = (v)->xy; \
    z = (v)->z; \
    HOLD2(x,z); \
    y = x >> 16; \
    HOLD(y); \
    x = (short)x; \
    HOLD(x)

void gteInterpolateShort(const PackedVector *far, const PackedVector *near, int factor, int *out) {
    /* FAKE(asm): preserve the GTE transfer order */
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");

    UNPACK(far);
    GTE_WRITE(8, factor);
    GTE_CONTROL(21, x);
    GTE_CONTROL(22, y);
    GTE_CONTROL(23, z);
    UNPACK(near);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("nop\n\tintpl");
    GTE_READ(9, x);
    GTE_READ(10, y);
    GTE_READ(11, z);
    x &= 0xffff;
    HOLD(x);
    y <<= 16;
    HOLD(y);
    x |= y;
    HOLD(x);
    out[0] = x;
    out[1] = z;
    FINISH();
}

void gteInterpolateUV(const unsigned char *far, const unsigned char *near, int factor, unsigned char *out) {
    /* FAKE(asm): preserve the GTE transfer order */
    register int x __asm__("$8");
    register int y __asm__("$9");

    x = far[0];
    y = far[1];
    HOLD2(x,y);
    GTE_WRITE(8, factor);
    GTE_CONTROL(21, x);
    GTE_CONTROL(22, y);
    x = near[0];
    y = near[1];
    HOLD2(x,y);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_RUN("nop\n\tintpl");
    GTE_READ(9, x);
    GTE_READ(10, y);
    out[0] = x;
    out[1] = y;
    FINISH();
}
