#include "gte_io.h"
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define HOLD3(x,y,z) __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z))

typedef unsigned Word;
typedef unsigned short Half;

/* The GTE transforms one packed column at a time. Keep the first two
 * results in a,b,c and d,e,f until the input has been consumed so the
 * destination can alias either matrix. HOLD keeps the SDK register order. */
#define SAVE_WORD(out, i, v) (out)[i] = (v)
#define KEEP_WORD(out, i, v) ((void)0)

#define MATRIX_REGISTERS  \
    /* FAKE(asm): keep the packed columns live between multiplies */ \
    register Word x __asm__("$8"); \
    register Word y __asm__("$9"); \
    register Word z __asm__("$10"); \
    register Word a __asm__("$11"); \
    register Word b __asm__("$12"); \
    register Word c __asm__("$13"); \
    register Word d __asm__("$14"); \
    register Word e __asm__("$15"); \
    register Word f __asm__("$24"); \
    register Word mask __asm__("$1"); \
    register Word *ret __asm__("$2");

#define LOAD_ROTATION(left)  \
    x = left[0]; \
    y = left[1]; \
    z = left[2]; \
    a = left[3]; \
    b = left[4]; \
    GTE_CONTROL(0, x); \
    GTE_CONTROL(1, y); \
    GTE_CONTROL(2, z); \
    GTE_CONTROL(3, a); \
    GTE_CONTROL(4, b);

#define FIRST_COLUMN(right)  \
    x = ((Half *)right)[0]; \
    y = right[1]; \
    z = right[3]; \
    HOLD3(x,y,z);

#define ROTATE_COLUMNS(right)  \
    __asm__ volatile(".set noat"); \
    mask = 0xffff0000u; \
    HOLD(mask); \
    y &= mask; \
    HOLD(y); \
    __asm__ volatile(".set at"); \
    x |= y; \
    GTE_WRITE(0, x); \
    GTE_WRITE(1, z); \
    GTE_RUN("mvmva 1, 0, 0, 3, 0"); \
    x = ((Half *)right)[1]; \
    y = right[2]; \
    z = ((short *)right)[7]; \
    HOLD3(x,y,z); \
    y <<= 16; \
    HOLD(y); \
    x |= y; \
    HOLD(x); \
    GTE_READ(9, a); \
    GTE_READ(10, b); \
    GTE_READ(11, c); \
    GTE_WRITE(0, x); \
    GTE_WRITE(1, z); \
    GTE_RUN("mvmva 1, 0, 0, 3, 0"); \
    x = ((Half *)right)[2]; \
    y = right[2]; \
    z = right[4]; \
    HOLD3(x,y,z); \
    __asm__ volatile(".set noat"); \
    mask = 0xffff0000u; \
    HOLD(mask); \
    y &= mask; \
    HOLD(y); \
    __asm__ volatile(".set at"); \
    x |= y; \
    HOLD(x); \
    GTE_READ(9, d); \
    GTE_READ(10, e); \
    GTE_READ(11, f); \
    GTE_WRITE(0, x); \
    GTE_WRITE(1, z); \
    GTE_RUN("mvmva 1, 0, 0, 3, 0");

#define OUTER_WORDS(out, STORE)  \
    a &= 65535; \
    HOLD(a); \
    d <<= 16; \
    HOLD(d); \
    d |= a; \
    HOLD(d); \
    STORE(out, 0, d); \
    __asm__ volatile("# store" ::: "memory"); /* FAKE(asm): separate output words */ \
    c &= 65535; \
    HOLD(c); \
    f <<= 16; \
    HOLD(f); \
    f |= c; \
    HOLD(f); \
    STORE(out, 3, f);

#define INNER_WORDS(out, STORE)  \
    x &= 65535; \
    HOLD(x); \
    b <<= 16; \
    HOLD(b); \
    x |= b; \
    HOLD(x); \
    STORE(out, 1, x); \
    __asm__ volatile("# store" ::: "memory"); /* FAKE(asm): separate output words */ \
    e &= 65535; \
    HOLD(e); \
    y <<= 16; \
    HOLD(y); \
    y |= e; \
    HOLD(y); \
    STORE(out, 2, y);

#define RETURN_MATRIX(out)  \
    HOLD(out); \
    ret = out; \
    HOLD(ret); \
    return ret


/* Signed translation addition traps on overflow in this SDK. */
#define ADD_TRANSLATION(x, delta) \
    __asm__ volatile("add %0, %0, %2" : "=r"(x) : "0"(x), "r"(delta))

Word *gteCompose(Word *left, Word *right, Word *dest) {
    MATRIX_REGISTERS
    register Word *out __asm__("$6") = dest; /* FAKE(asm): preserve the destination argument */

    LOAD_ROTATION(left)
    FIRST_COLUMN(right)
    ROTATE_COLUMNS(right)
    OUTER_WORDS(out, SAVE_WORD)
    GTE_READ(9, x);
    GTE_READ(10, y);
    GTE_STORE(11, out, 16);

    c = ((Half *)right)[10];
    d = right[6];
    z = right[7];
    HOLD3(c,d,z);
    d <<= 16;
    HOLD(d);
    c |= d;
    GTE_WRITE(0, c);
    GTE_WRITE(1, z);
    GTE_RUN("mvmva 1, 0, 0, 3, 0");
    b <<= 16;
    HOLD(b);
    x &= 65535;
    HOLD(x);
    x |= b;
    HOLD(x);
    out[1] = x;
    __asm__ volatile("# store" ::: "memory"); /* FAKE(asm): separate output words */
    e &= 65535;
    HOLD(e);
    y <<= 16;
    HOLD(y);
    y |= e;
    HOLD(y);
    out[2] = y;
    GTE_READ(9, x);
    GTE_READ(10, y);
    GTE_READ(11, z);
    a = left[5];
    b = left[6];
    c = left[7];
    HOLD3(a,b,c);
    ADD_TRANSLATION(x, a);
    ADD_TRANSLATION(y, b);
    ADD_TRANSLATION(z, c);
    out[5] = x;
    out[6] = y;
    out[7] = z;
    __asm__ volatile("# store" ::: "memory"); /* FAKE(asm): finish the translation first */
    RETURN_MATRIX(out);
}

Word *gsMultiplyMatrix(Word *left, Word *right, Word *dest) {
    MATRIX_REGISTERS
    register Word *out __asm__("$6") = dest; /* FAKE(asm): keep the destination in place */

    LOAD_ROTATION(left)
    FIRST_COLUMN(right)
    ROTATE_COLUMNS(right)
    OUTER_WORDS(out, SAVE_WORD)
    GTE_READ(9, x);
    GTE_READ(10, y);
    INNER_WORDS(out, SAVE_WORD)
    GTE_STORE(11, out, 16);
    RETURN_MATRIX(out);
}

Word *gteMultiplyCurrent(Word *right, Word *dest) {
    MATRIX_REGISTERS
    register Word *out __asm__("$5") = dest; /* FAKE(asm): keep the destination in place */

    FIRST_COLUMN(right)
    ROTATE_COLUMNS(right)
    OUTER_WORDS(out, SAVE_WORD)
    GTE_READ(9, x);
    GTE_READ(10, y);
    INNER_WORDS(out, SAVE_WORD)
    GTE_STORE(11, out, 16);
    RETURN_MATRIX(out);
}

Word *gsPostMultiplyMatrix(Word *left, Word *right) {
    MATRIX_REGISTERS
    register Word *out __asm__("$4") = left; /* FAKE(asm): keep the destination in place */

    LOAD_ROTATION(left)
    FIRST_COLUMN(right)
    ROTATE_COLUMNS(right)
    OUTER_WORDS(out, SAVE_WORD)
    GTE_READ(9, x);
    GTE_READ(10, y);
    INNER_WORDS(out, SAVE_WORD)
    GTE_STORE(11, out, 16);
    RETURN_MATRIX(out);
}

Word *gsPreMultiplyMatrix(Word *left, Word *right) {
    MATRIX_REGISTERS
    register Word *out __asm__("$5") = right; /* FAKE(asm): keep the destination in place */

    LOAD_ROTATION(left)
    FIRST_COLUMN(right)
    ROTATE_COLUMNS(right)
    OUTER_WORDS(out, SAVE_WORD)
    GTE_READ(9, x);
    GTE_READ(10, y);
    INNER_WORDS(out, SAVE_WORD)
    GTE_STORE(11, out, 16);
    RETURN_MATRIX(out);
}

Word *gteMultiplyInPlace(Word *right) {
    MATRIX_REGISTERS
    register Word *out __asm__("$4") = right; /* FAKE(asm): keep the destination in place */

    x = right[0];
    y = right[1];
    z = right[3];
    HOLD3(x,y,z);
    x &= 65535;
    HOLD(x);
    ROTATE_COLUMNS(right)
    OUTER_WORDS(out, SAVE_WORD)
    GTE_READ(9, x);
    GTE_READ(10, y);
    INNER_WORDS(out, SAVE_WORD)
    GTE_STORE(11, out, 16);
    RETURN_MATRIX(out);
}

Word *gteMultiplyToRotation(Word *left, Word *right) {
    MATRIX_REGISTERS
    register Word *out __asm__("$4") = left; /* FAKE(asm): keep the destination in place */

    LOAD_ROTATION(left)
    FIRST_COLUMN(right)
    ROTATE_COLUMNS(right)
    OUTER_WORDS(out, KEEP_WORD)
    GTE_READ(9, x);
    GTE_READ(10, y);
    GTE_READ(11, z);
    INNER_WORDS(out, KEEP_WORD)
    GTE_CONTROL(0, d);
    GTE_CONTROL(1, x);
    GTE_CONTROL(2, y);
    GTE_CONTROL(3, f);
    GTE_CONTROL(4, z);
    RETURN_MATRIX(out);
}

Word *gteRotateLong(Word *matrix, const void *v, Word *dest) {
    MATRIX_REGISTERS
    register Word *out __asm__("$6") = dest; /* FAKE(asm): preserve the destination argument */

    LOAD_ROTATION(matrix)
    GTE_VERTEX(v);
    GTE_RUN("mvmva 1, 0, 0, 3, 0");
    GTE_MAC(out);
    RETURN_MATRIX(out);
}

Half *gteRotateShort(Word *matrix, const void *v, Half *dest) {
    MATRIX_REGISTERS
    register Half *out __asm__("$6") = dest; /* FAKE(asm): preserve the destination argument */

    LOAD_ROTATION(matrix)
    GTE_VERTEX(v);
    GTE_RUN("mvmva 1, 0, 0, 3, 0");
    GTE_READ(9, x);
    GTE_READ(10, y);
    GTE_READ(11, z);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    __asm__ volatile("# store" ::: "memory"); /* FAKE(asm): finish the vector first */
    HOLD(out);
    ret = (Word *)out;
    HOLD(ret);
    return (Half *)ret;
}
