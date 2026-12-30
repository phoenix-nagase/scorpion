#include "gte_io.h"
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD3(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))

#define HOLD2(x,y) __asm__ volatile("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))

#define SPLIT(lo,hi) \
    if (lo < 0) { \
        HOLD(hi); \
        lo = -lo; HOLD(lo); \
        hi = lo >> 15; \
        lo &= 0x7fff; HOLD2(hi,lo); \
        hi = -hi; HOLD(hi); \
        lo = -lo; \
    } else { \
        HOLD(lo); hi = lo >> 15; \
        lo &= 0x7fff; \
    } \
    HOLD2(hi,lo)

#define RESTORE(hi) \
    if (hi < 0) { \
        hi = -hi; HOLD(hi); \
        hi <<= 3; HOLD(hi); \
        hi = -hi; \
    } else { \
        hi <<= 3; \
    } \
    HOLD(hi)

/* Rotate the signed high and low parts separately to fit the GTE inputs. */
int *gsRotateVector(const int *matrix, const int *vector, int *dest) {
    /* FAKE(asm): keep the high halves live across the second rotation */
    register int *out __asm__("$6") = dest;
    register int x __asm__("$8");
    register int y __asm__("$9");
    register int z __asm__("$10");
    register int a __asm__("$11");
    register int b __asm__("$12");
    register int c __asm__("$13");

    x = matrix[0];
    y = matrix[1];
    z = matrix[2];
    a = matrix[3];
    b = matrix[4];
    __asm__ volatile("" : : "r"(x), "r"(y), "r"(z), "r"(a), "r"(b)); /* FAKE(asm): group loads */
    GTE_CONTROL(0, x);
    GTE_CONTROL(1, y);
    GTE_CONTROL(2, z);
    GTE_CONTROL(3, a);
    GTE_CONTROL(4, b);
    x = vector[0];
    y = vector[1];
    z = vector[2];
    HOLD3(x,y,z);
    a = x >> 15; SPLIT(x,a);
    b = y >> 15; SPLIT(y,b);
    c = z >> 15; SPLIT(z,c);
    GTE_WRITE(9, a);
    GTE_WRITE(10, b);
    GTE_WRITE(11, c);
    GTE_RUN("mvmva 0, 0, 3, 3, 0");
    GTE_READ(25, a);
    GTE_READ(26, b);
    GTE_READ(27, c);
    GTE_WRITE(9, x);
    GTE_WRITE(10, y);
    GTE_WRITE(11, z);
    GTE_RUN("mvmva 1, 0, 3, 3, 0");
    RESTORE(a);
    RESTORE(b);
    RESTORE(c);
    GTE_READ(25, x);
    GTE_READ(26, y);
    GTE_READ(27, z);
    x += a;
    y += b;
    z += c;
    HOLD3(x,y,z);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    __asm__ volatile("# stores" ::: "memory"); /* FAKE(asm): finish writes before return */
    HOLD(out);
    return out;
}
