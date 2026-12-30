#include "gte_io.h"
typedef unsigned U;
extern int gGsFlag7, gGsFlag8, gGsViewScale, gGsViewOffset;

#define KEEP(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define ADD(p,b,i) __asm__ volatile("add %0, %1, %2" : "=r"(p) : "r"(b), "r"(i))
#define RETURN(n) do { __asm__ volatile("addiu %0, $0, " #n : "=r"(result)); return result; } while (0)
#define CHECK(a,b) do { test = (a) < (b); KEEP(test); if (!test) goto reject; } while (0)

int gsProjectF3(int *depth, U *face, U vertices) {
    /* FAKE(asm): keep vertex indices and transformed depths in the same registers */
    register U x __asm__("$11");
    register U y __asm__("$12");
    register U z __asm__("$13");
    register U p __asm__("$10");
    register int dbl __asm__("$24");
    register int ignore __asm__("$25");
    register int offset __asm__("$12");
    register int value __asm__("$8");
    register int d0 __asm__("$9");
    register int d1 __asm__("$10");
    register int d2 __asm__("$11");
    register int test __asm__("$1");
    register int result __asm__("$2");

    x = face[2]; KEEP(x);
    y = face[3]; KEEP(y);
    x >>= 16; KEEP(x);
    x <<= 3; ADD(p,vertices,x);
    GTE_VERTEX(p);
    z = y & 0xffff; KEEP(z);
    z <<= 3; ADD(p,vertices,z);
    GTE_LOAD(2,p,0);
    GTE_LOAD(3,p,4);
    y >>= 16; KEEP(y);
    y <<= 3; ADD(p,vertices,y);
    GTE_LOAD(4,p,0);
    GTE_LOAD(5,p,4);
    GTE_RUN("nop\n\trtpt");
    dbl = gGsFlag8; KEEP(dbl);
    ignore = gGsFlag7; KEEP(ignore);
    offset = gGsViewOffset; KEEP(offset);
    if (!ignore) {
        GTE_STATUS(31,value);
        GTE_STATUS(31,value);
        GTE_OP("nop");
        GTE_OP(".set noat");
        test = 0x7f87e000; KEEP(test);
        value &= test; KEEP(value);
        GTE_OP(".set at");
        if (value) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_OP("nclip");
    if (!dbl) {
        GTE_READ(24,value);
        GTE_READ(24,value);
        GTE_OP("nop");
        if (value <= 0) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_READ(17,d0);
    GTE_READ(18,d1);
    GTE_READ(19,d2);
    GTE_OP("avsz3");
    GTE_OP(".set noat");
    CHECK(offset,d0);
    CHECK(offset,d1);
    CHECK(offset,d2);
    GTE_OP(".set at");
    GTE_READ(7,value);
    GTE_READ(7,value);
    offset = gGsViewScale; KEEP(offset);
    *depth = value;
    __asm__ volatile("" ::: "memory"); /* FAKE(asm): publish the depth before the far clip */
    GTE_OP(".set noat");
    CHECK(value,offset);
    GTE_OP(".set at");
    RETURN(1);
reject:
    RETURN(0);
}

int gsProjectFT3(int *depth, U *face, U vertices) {
    /* FAKE(asm): keep vertex indices and transformed depths in the same registers */
    register U x __asm__("$11");
    register U y __asm__("$12");
    register U z __asm__("$13");
    register U p __asm__("$10");
    register int dbl __asm__("$24");
    register int ignore __asm__("$25");
    register int offset __asm__("$12");
    register int value __asm__("$8");
    register int d0 __asm__("$9");
    register int d1 __asm__("$10");
    register int d2 __asm__("$11");
    register int test __asm__("$1");
    register int result __asm__("$2");

    x = ((unsigned short *)face)[9]; KEEP(x);
    y = face[5]; KEEP(y);
    x <<= 3; ADD(p,vertices,x);
    GTE_VERTEX(p);
    z = y & 0xffff; KEEP(z);
    z <<= 3; ADD(p,vertices,z);
    GTE_LOAD(2,p,0);
    GTE_LOAD(3,p,4);
    y >>= 16; KEEP(y);
    y <<= 3; ADD(p,vertices,y);
    GTE_LOAD(4,p,0);
    GTE_LOAD(5,p,4);
    GTE_OP("rtpt");
    dbl = gGsFlag8; KEEP(dbl);
    ignore = gGsFlag7; KEEP(ignore);
    offset = gGsViewOffset; KEEP(offset);
    if (!ignore) {
        GTE_STATUS(31,value);
        GTE_STATUS(31,value);
        GTE_OP(".set noat");
        test = 0x7f87e000; KEEP(test);
        value &= test; KEEP(value);
        GTE_OP(".set at");
        if (value) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_OP("nclip");
    if (!dbl) {
        GTE_READ(24,value);
        GTE_OP("nop");
        if (value <= 0) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_READ(17,d0);
    GTE_READ(18,d1);
    GTE_READ(19,d2);
    GTE_OP("avsz3");
    GTE_OP(".set noat");
    CHECK(offset,d0);
    CHECK(offset,d1);
    CHECK(offset,d2);
    GTE_OP(".set at");
    GTE_READ(7,value);
    offset = gGsViewScale; KEEP(offset);
    *depth = value;
    __asm__ volatile("" ::: "memory"); /* FAKE(asm): publish the depth before the far clip */
    GTE_OP(".set noat");
    CHECK(value,offset);
    GTE_OP(".set at");
    RETURN(1);
reject:
    RETURN(0);
}

int gsProjectG3(int *depth, U *face, U vertices) {
    /* FAKE(asm): keep vertex indices and transformed depths in the same registers */
    register U x __asm__("$11");
    register U y __asm__("$12");
    register U z __asm__("$13");
    register U p __asm__("$10");
    register int dbl __asm__("$24");
    register int ignore __asm__("$25");
    register int offset __asm__("$12");
    register int value __asm__("$8");
    register int d0 __asm__("$9");
    register int d1 __asm__("$10");
    register int d2 __asm__("$11");
    register int test __asm__("$1");
    register int result __asm__("$2");

    x = face[2]; KEEP(x);
    y = face[3]; KEEP(y);
    z = face[4]; KEEP(z);
    x >>= 16; KEEP(x);
    x <<= 3; ADD(p,vertices,x);
    GTE_VERTEX(p);
    y >>= 16; KEEP(z);
    y <<= 3; ADD(p,vertices,y);
    GTE_LOAD(2,p,0);
    GTE_LOAD(3,p,4);
    z >>= 16; KEEP(z);
    z <<= 3; ADD(p,vertices,z);
    GTE_LOAD(4,p,0);
    GTE_LOAD(5,p,4);
    GTE_RUN("nop\n\trtpt");
    dbl = gGsFlag8; KEEP(dbl);
    ignore = gGsFlag7; KEEP(ignore);
    offset = gGsViewOffset; KEEP(offset);
    if (!ignore) {
        GTE_STATUS(31,value);
        GTE_STATUS(31,value);
        GTE_OP("nop");
        GTE_OP(".set noat");
        test = 0x7f87e000; KEEP(test);
        value &= test; KEEP(value);
        GTE_OP(".set at");
        if (value) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_OP("nclip");
    if (!dbl) {
        GTE_READ(24,value);
        GTE_READ(24,value);
        GTE_OP("nop");
        if (value <= 0) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_READ(17,d0);
    GTE_READ(18,d1);
    GTE_READ(19,d2);
    GTE_OP("avsz3");
    GTE_OP(".set noat");
    CHECK(offset,d0);
    CHECK(offset,d1);
    CHECK(offset,d2);
    GTE_OP(".set at");
    GTE_READ(7,value);
    GTE_READ(7,value);
    offset = gGsViewScale; KEEP(offset);
    *depth = value;
    __asm__ volatile("" ::: "memory"); /* FAKE(asm): publish the depth before the far clip */
    GTE_OP(".set noat");
    CHECK(value,offset);
    GTE_OP(".set at");
    RETURN(1);
reject:
    RETURN(0);
}

int gsProjectGT3(int *depth, U *face, U vertices) {
    /* FAKE(asm): keep vertex indices and transformed depths in the same registers */
    register U x __asm__("$11");
    register U y __asm__("$12");
    register U z __asm__("$13");
    register U p __asm__("$10");
    register int dbl __asm__("$24");
    register int ignore __asm__("$25");
    register int offset __asm__("$12");
    register int value __asm__("$8");
    register int d0 __asm__("$9");
    register int d1 __asm__("$10");
    register int d2 __asm__("$11");
    register int test __asm__("$1");
    register int result __asm__("$2");

    x = face[4]; KEEP(x);
    y = face[5]; KEEP(y);
    z = face[6]; KEEP(z);
    x >>= 16; KEEP(x);
    x <<= 3; ADD(p,vertices,x);
    GTE_VERTEX(p);
    y >>= 16; KEEP(z);
    y <<= 3; ADD(p,vertices,y);
    GTE_LOAD(2,p,0);
    GTE_LOAD(3,p,4);
    z >>= 16; KEEP(z);
    z <<= 3; ADD(p,vertices,z);
    GTE_LOAD(4,p,0);
    GTE_LOAD(5,p,4);
    GTE_RUN("nop\n\trtpt");
    dbl = gGsFlag8; KEEP(dbl);
    ignore = gGsFlag7; KEEP(ignore);
    offset = gGsViewOffset; KEEP(offset);
    if (!ignore) {
        GTE_STATUS(31,value);
        GTE_STATUS(31,value);
        GTE_OP("nop");
        GTE_OP(".set noat");
        test = 0x7f87e000; KEEP(test);
        value &= test; KEEP(value);
        GTE_OP(".set at");
        if (value) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_OP("nclip");
    if (!dbl) {
        GTE_READ(24,value);
        GTE_READ(24,value);
        GTE_OP("nop");
        if (value <= 0) goto reject; /* FAKE(goto): common rejection path */
    }
    GTE_READ(17,d0);
    GTE_READ(18,d1);
    GTE_READ(19,d2);
    GTE_OP("avsz3");
    GTE_OP(".set noat");
    CHECK(offset,d0);
    CHECK(offset,d1);
    CHECK(offset,d2);
    GTE_OP(".set at");
    GTE_READ(7,value);
    GTE_READ(7,value);
    offset = gGsViewScale; KEEP(offset);
    *depth = value;
    __asm__ volatile("" ::: "memory"); /* FAKE(asm): publish the depth before the far clip */
    GTE_OP(".set noat");
    CHECK(value,offset);
    GTE_OP(".set at");
    RETURN(1);
reject:
    RETURN(0);
}
