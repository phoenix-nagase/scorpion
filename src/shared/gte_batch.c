#include "gte_io.h"

typedef unsigned short Half;

/* The SDK uses trapping pointer and counter increments. */
#define STEP(x,n) __asm__ volatile("addi %0, %0, " #n : "=r"(x) : "0"(x))
#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define GROUP(x,y,z) __asm__ volatile("" : : "r"(x), "r"(y), "r"(z))
#define STORED() __asm__ volatile("" ::: "memory")

void gteProjectBatch(const void *verts, int *xy, Half *depth, Half *flags, int count) {
    /* FAKE(asm): pin depth, flags and count across the loop */
    register int n __asm__("$8") = count;
    register unsigned status __asm__("$9");
    register int z __asm__("$10");

    HOLD(n);
    GTE_OP("nop");
    do {
        GTE_VERTEX(verts);
        GTE_RUN("rtps");
        STEP(verts,8);
        STEP(n,-1);
        GTE_STORE(14, xy, 0);
        GTE_READ(19, z);
        GTE_STATUS(31, status);
        *depth = z;
        STORED();
        status >>= 12;
        HOLD(status);
        *flags = status;
        STORED();
        STEP(xy,4);
        STEP(depth,2);
        STEP(flags,2);
    } while (n > 0);
}

void gteProjectTriples(const void *verts, int *xy, Half *depth, Half *flags, int count) {
    /* FAKE(asm): pin depths, flags and count across the loop */
    register int n __asm__("$8") = count;
    register unsigned status __asm__("$9");
    register int z0 __asm__("$10");
    register int z1 __asm__("$11");
    register int z2 __asm__("$12");

    HOLD(n);
    GTE_OP("nop");
    do {
        GTE_VERTEX(verts);
        GTE_LOAD(2, verts, 8);
        GTE_LOAD(3, verts, 12);
        GTE_LOAD(4, verts, 16);
        GTE_LOAD(5, verts, 20);
        GTE_RUN("rtpt");
        STEP(verts,24);
        STEP(n,-1);
        GTE_STORE(12, xy, 0);
        GTE_STORE(13, xy, 4);
        GTE_STORE(14, xy, 8);
        GTE_READ(17, z0);
        GTE_READ(18, z1);
        GTE_READ(19, z2);
        GTE_STATUS(31, status);
        depth[0] = z0;
        depth[1] = z1;
        depth[2] = z2;
        STORED();
        status >>= 12;
        HOLD(status);
        *flags = status;
        STORED();
        STEP(xy,12);
        STEP(depth,6);
        STEP(flags,2);
    } while (n > 0);
}

int gteProjectFour(const void *a, const void *b, const void *c, const void *d,
                   int *volatile xy0, int *volatile xy1, int *volatile xy2,
                   int *volatile xy3, int *volatile factor, int *volatile flags) {
    /* FAKE(asm): reuse the three SDK result pointers between transforms */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int first __asm__("$3");
    register int last __asm__("$8");
    register int depth __asm__("$2");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = xy0;
    q = xy1;
    r = xy2;
    GROUP(p,q,r);
    GTE_STORE(12, p, 0);
    GTE_STORE(13, q, 0);
    GTE_STORE(14, r, 0);
    GTE_STATUS(31, first);
    GTE_VERTEX(d);
    GTE_RUN("rtps");
    p = xy3;
    q = factor;
    r = flags;
    GROUP(p,q,r);
    GTE_STORE(14, p, 0);
    GTE_STORE(8, q, 0);
    GTE_STATUS(31, last);
    GTE_READ(19, depth);
    last |= first;
    HOLD(last);
    *r = last;
    STORED();
    return depth >> 2;
}

int gsProjectDoubleSided(const void *a, const void *b, const void *c, int *xy0,
                         int *volatile xy1, int *volatile xy2, int *volatile factor, int *volatile flags) {
    /* FAKE(asm): keep the output registers in load order */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int *s __asm__("$11");
    register int status __asm__("$8");
    int depth;

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = xy1;
    q = xy2;
    r = factor;
    s = flags;
    __asm__("" : : "r"(p), "r"(q), "r"(r), "r"(s)); /* FAKE(asm): load all pointers before storing */
    GTE_STORE(12, xy0, 0);
    GTE_STORE(13, p, 0);
    GTE_STORE(14, q, 0);
    GTE_STATUS(31, status);
    GTE_STORE(8, r, 0);
    *s = status;
    STORED();
    GTE_OP("avsz3");
    GTE_READ(7, depth);
    return depth;
}

int gteProjectFourAverage(const void *a, const void *b, const void *c, const void *d,
                   int *volatile xy0, int *volatile xy1, int *volatile xy2,
                   int *volatile xy3, int *volatile factor, int *volatile flags) {
    /* FAKE(asm): reuse the three SDK result pointers between transforms */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int first __asm__("$3");
    register int last __asm__("$8");
    register int depth __asm__("$2");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = xy0;
    q = xy1;
    r = xy2;
    GROUP(p,q,r);
    GTE_STORE(12, p, 0);
    GTE_STORE(13, q, 0);
    GTE_STORE(14, r, 0);
    GTE_STATUS(31, first);
    GTE_VERTEX(d);
    GTE_RUN("rtps");
    p = xy3;
    q = factor;
    r = flags;
    GROUP(p,q,r);
    GTE_STORE(14, p, 0);
    GTE_STATUS(31, last);
    GTE_STORE(8, q, 0);
    last |= first;
    HOLD(last);
    *r = last;
    STORED();
    GTE_OP("avsz4");
    GTE_READ(7, depth);
    return depth;
}

/* Test winding using the new screen point and the previous two in the FIFO. */
int gteProjectClip(const void *point, int *factor, int *flags) {
    int status, area;
    GTE_VERTEX(point);
    GTE_RUN("rtps");
    GTE_STATUS(31, status);
    GTE_STORE(8, factor, 0);
    *flags = status;
    STORED();
    GTE_OP("nclip");
    GTE_READ(24, area);
    return area;
}
