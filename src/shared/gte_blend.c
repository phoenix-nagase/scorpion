#include "gte_io.h"
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD3(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))

#define HOLD2(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define FINISH() __asm__ volatile("# stores" ::: "memory")

void gteBlendVector(const int *a, const int *b, int wa, int wb, int *volatile out) {
    /* FAKE(asm): pin SDK transfer registers across the two GTE operations */
    register int delay __asm__("$2");
    register int *dst __asm__("$8");

    GTE_WRITE(8, wa);
    GTE_VECTOR(a);
    GTE_RUN("gpf 1");

    GTE_READ(31, delay);
    GTE_WRITE(8, wb);
    GTE_VECTOR(b);
    GTE_RUN("gpl 1");
    dst = out;
    HOLD(dst);
    GTE_RESULT(dst);
}

void gteBlendVectorRaw(const int *a, const int *b, int wa, int wb, int *volatile out) {
    /* FAKE(asm): pin SDK transfer registers across the two GTE operations */
    register int delay __asm__("$2");
    register int *dst __asm__("$8");

    GTE_WRITE(8, wa);
    GTE_VECTOR(a);
    GTE_RUN("gpf 0");

    GTE_READ(31, delay);
    GTE_WRITE(8, wb);
    GTE_VECTOR(b);
    GTE_RUN("gpl 0");
    dst = out;
    HOLD(dst);
    GTE_RESULT(dst);
}

void gteBlendShort(const int *a, const int *b, int wa, int wb, int *volatile out) {
    /* FAKE(asm): pin SDK transfer registers across the two GTE operations */
    register int delay __asm__("$2");
    register int *dst __asm__("$13");
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");

    x = a[0];
    z = a[1];
    HOLD2(x,z);
    y = x >> 16;
    HOLD(y);
    x &= 0xffff;
    z &= 0xffff;
    HOLD3(x,y,z);
    GTE_WRITE(8, wa);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("gpf 1");

    x = b[0];
    z = b[1];
    HOLD2(x,z);
    y = x >> 16;
    HOLD(y);
    x &= 0xffff;
    z &= 0xffff;
    HOLD3(x,y,z);
    GTE_READ(31, delay);
    GTE_WRITE(8, wb);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("gpl 1");
    GTE_READ(9, x);
    GTE_READ(10, y);
    x &= 0xffff;
    HOLD(x);
    y <<= 16;
    HOLD(y);
    x |= y;
    HOLD(x);
    dst = out;
    HOLD(dst);
    GTE_READ(11, z);
    dst[0] = x;
    dst[1] = z;
    FINISH();
}

void gteBlendShortRaw(const int *a, const int *b, int wa, int wb, int *volatile out) {
    /* FAKE(asm): pin SDK transfer registers across the two GTE operations */
    register int delay __asm__("$2");
    register int *dst __asm__("$13");
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");

    x = a[0];
    z = a[1];
    HOLD2(x,z);
    y = x >> 16;
    HOLD(y);
    x &= 0xffff;
    z &= 0xffff;
    HOLD3(x,y,z);
    GTE_WRITE(8, wa);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("gpf 0");

    x = b[0];
    z = b[1];
    HOLD2(x,z);
    y = x >> 16;
    HOLD(y);
    x &= 0xffff;
    z &= 0xffff;
    HOLD3(x,y,z);
    GTE_READ(31, delay);
    GTE_WRITE(8, wb);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("gpl 0");
    GTE_READ(9, x);
    GTE_READ(10, y);
    x &= 0xffff;
    HOLD(x);
    y <<= 16;
    HOLD(y);
    x |= y;
    HOLD(x);
    dst = out;
    HOLD(dst);
    GTE_READ(11, z);
    dst[0] = x;
    dst[1] = z;
    FINISH();
}

void gteBlendUV(const unsigned char *a, const unsigned char *b, int wa, int wb, unsigned char *volatile out) {
    /* FAKE(asm): pin SDK transfer registers across the two GTE operations */
    register int delay __asm__("$2");
    register unsigned char *dst __asm__("$13");
    register int x __asm__("$8");
    register int y __asm__("$9");

    x = a[0];
    y = a[1];
    HOLD2(x,y);
    GTE_WRITE(8, wa);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_RUN("gpf 1");

    x = b[0];
    y = b[1];
    HOLD2(x,y);
    GTE_READ(31, delay);
    GTE_WRITE(8, wb);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_RUN("gpl 1");
    GTE_READ(9, x);
    GTE_READ(10, y);
    dst = out;
    HOLD(dst);
    dst[0] = x;
    dst[1] = y;
    FINISH();
}

void gteBlendRGB(const unsigned char *a, const unsigned char *b, int wa, int wb, unsigned char *volatile out) {
    /* FAKE(asm): pin SDK transfer registers across the two GTE operations */
    register int delay __asm__("$2");
    register unsigned char *dst __asm__("$13");
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");

    x = a[0];
    y = a[1];
    z = a[2];
    HOLD3(x,y,z);
    GTE_WRITE(8, wa);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("gpf 1");

    x = b[0];
    y = b[1];
    z = b[2];
    HOLD3(x,y,z);
    GTE_READ(31, delay);
    GTE_WRITE(8, wb);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("gpl 1");
    GTE_READ(9, x);
    GTE_READ(10, y);
    GTE_READ(11, z);
    dst = out;
    HOLD(dst);
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    FINISH();
}
