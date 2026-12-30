#include "gte_io.h"

#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define WRITTEN() __asm__ volatile("" ::: "memory")
#define DELAY() GTE_OP("nop")
#define STEP(n) __asm__ volatile("addi %0, %0, -1" : "=r"(n) : "0"(n))

int gsProjectQuad(void *a, void *b, void *c,
             void *d, int *volatile xy0, int *volatile xy1,
             int *volatile xy2, int *volatile xy3, int *volatile fog,
             int *volatile depth, int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int result __asm__("$2");
    register int status __asm__("$3");
    register int z __asm__("$8");
    register int *t __asm__("$11");
    register int extra __asm__("$11");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = flags;
    HOLD(p);
    GTE_STATUS(31,status);
    DELAY();
    *p = status;
    WRITTEN();
    GTE_OP("nclip");
    p = xy0; HOLD(p);
    q = xy1; HOLD(q);
    r = xy2; HOLD(r);
    GTE_READ(24,result);
    DELAY();
    if (result > 0) {
        GTE_STORE(12,p,0);
        GTE_STORE(13,q,0);
        GTE_STORE(14,r,0);
        GTE_VERTEX(d);
        GTE_RUN("rtps");
        p = xy3; HOLD(p);
        q = fog; HOLD(q);
        r = flags; HOLD(r);
        GTE_STORE(14,p,0);
        GTE_STATUS(31,extra);
        GTE_STORE(8,q,0);
        extra |= status; HOLD(extra);
        *r = extra; WRITTEN();
        GTE_OP("avsz4");
        q = depth; HOLD(q);
        GTE_READ(7,z);
        DELAY();
        *q = z;
        WRITTEN();
    }
    return result;
}

int gteFogPoint(void *a, void *normal, void *color,
             int *xy, int *volatile rgb, int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int value __asm__("$2");

    GTE_VERTEX(a);
    GTE_RUN("rtps");
    p = flags; HOLD(p);
    GTE_STATUS(31,value);
    GTE_STORE(14,xy,0);
    *p = value; WRITTEN();
    GTE_VERTEX(normal);
    GTE_LOAD(6,color,0);
    GTE_RUN("ncds");
    p = rgb; HOLD(p);
    DELAY();
    GTE_READ(19,value);
    GTE_STORE(22,p,0);
    return value >> 2;
}

int gteFogTriple(void *a, void *b, void *c,
             void *n0, void *volatile n1, void *volatile n2,
             void *volatile color, int *volatile xy0, int *volatile xy1,
             int *volatile xy2, int *volatile rgb0, int *volatile rgb1,
             int *volatile rgb2, int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int *t __asm__("$11");
    register int *u __asm__("$12");
    register int *w __asm__("$13");
    register int *h __asm__("$14");
    register int value __asm__("$2");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    t = n1; HOLD(t);
    u = n2; HOLD(u);
    w = color; HOLD(w);
    p = xy0; HOLD(p);
    q = xy1; HOLD(q);
    r = xy2; HOLD(r);
    h = flags; HOLD(h);
    GTE_STORE(12,p,0);
    GTE_STORE(13,q,0);
    GTE_STATUS(31,value);
    GTE_STORE(14,r,0);
    *h = value; WRITTEN();
    GTE_VERTICES(n0,t,u);
    GTE_LOAD(6,w,0);
    GTE_RUN("ncdt");
    p = rgb0; HOLD(p);
    q = rgb1; HOLD(q);
    r = rgb2; HOLD(r);
    GTE_STORE(20,p,0);
    GTE_STORE(21,q,0);
    GTE_STORE(22,r,0);
    GTE_READ(19,value);
    return value >> 2;
}

int gsProjectFogTriangle(void *a, void *b, void *c,
             void *n0, void *volatile n1, void *volatile n2,
             void *volatile color, int *volatile xy0, int *volatile xy1,
             int *volatile xy2, int *volatile rgb0, int *volatile rgb1,
             int *volatile rgb2, int *volatile depth,
             int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int result __asm__("$2");
    register int status __asm__("$9");
    register int z __asm__("$8");
    register int *t __asm__("$11");
    register int *u __asm__("$12");
    register int *w __asm__("$13");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = flags;
    HOLD(p);
    GTE_STATUS(31,status);
    DELAY();
    *p = status;
    WRITTEN();
    GTE_OP("nclip");
    p = n1; HOLD(p);
    q = n2; HOLD(q);
    r = color; HOLD(r);
    GTE_READ(24,result);
    DELAY();
    GTE_LOAD(0,n0,0);
    if (result > 0) {
        GTE_LOAD(1,n0,4);
        GTE_LOAD(2,p,0); GTE_LOAD(3,p,4);
        GTE_LOAD(4,q,0); GTE_LOAD(5,q,4);
        GTE_LOAD(6,r,0);
        GTE_RUN("ncdt");
        p = xy0; HOLD(p);
        q = xy1; HOLD(q);
        r = xy2; HOLD(r);
        t = rgb0; HOLD(t);
        u = rgb1; HOLD(u);
        w = rgb2; HOLD(w);
        GTE_STORE(12,p,0);
        GTE_STORE(13,q,0);
        GTE_STORE(14,r,0);
        GTE_STORE(20,t,0);
        GTE_STORE(21,u,0);
        GTE_STORE(22,w,0);
        GTE_RUN("avsz3");
        q = depth; HOLD(q);
        GTE_READ(7,z);
        DELAY();
        *q = z;
        WRITTEN();
    }
    return result;
}

int gsProjectLitTriangle(void *a, void *b, void *c,
             void *n0, void *volatile n1, void *volatile n2,
             void *volatile color, int *volatile xy0, int *volatile xy1,
             int *volatile xy2, int *volatile rgb0, int *volatile rgb1,
             int *volatile rgb2, int *volatile depth,
             int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int result __asm__("$2");
    register int status __asm__("$9");
    register int z __asm__("$8");
    register int *t __asm__("$11");
    register int *u __asm__("$12");
    register int *w __asm__("$13");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = flags;
    HOLD(p);
    GTE_STATUS(31,status);
    DELAY();
    *p = status;
    WRITTEN();
    GTE_OP("nclip");
    p = n1; HOLD(p);
    q = n2; HOLD(q);
    r = color; HOLD(r);
    GTE_READ(24,result);
    DELAY();
    GTE_LOAD(0,n0,0);
    if (result > 0) {
        GTE_LOAD(1,n0,4);
        GTE_LOAD(2,p,0); GTE_LOAD(3,p,4);
        GTE_LOAD(4,q,0); GTE_LOAD(5,q,4);
        GTE_LOAD(6,r,0);
        GTE_RUN("ncct");
        p = xy0; HOLD(p);
        q = xy1; HOLD(q);
        r = xy2; HOLD(r);
        t = rgb0; HOLD(t);
        u = rgb1; HOLD(u);
        w = rgb2; HOLD(w);
        GTE_STORE(12,p,0);
        GTE_STORE(13,q,0);
        GTE_STORE(14,r,0);
        GTE_STORE(20,t,0);
        GTE_STORE(21,u,0);
        GTE_STORE(22,w,0);
        GTE_RUN("avsz3");
        q = depth; HOLD(q);
        GTE_READ(7,z);
        DELAY();
        *q = z;
        WRITTEN();
    }
    return result;
}

int gteProjectSpecular(void *a, void *normal, void *color,
             int *xy, int *volatile rgb, int volatile count,
             int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int value __asm__("$2");
    register int n __asm__("$8");

    GTE_VERTEX(a);
    GTE_RUN("rtps");
    p = flags; HOLD(p);
    GTE_STATUS(31,value);
    DELAY();
    *p = value; WRITTEN();
    GTE_VERTEX(normal);
    GTE_RUN("mvmva 1, 1, 0, 3, 1");
    n = count; HOLD(n);
    do {
        GTE_OP("sqr 1");
        STEP(n);
    } while (n > 0);
    GTE_LOAD(6,color,0);
    GTE_RUN("cdp");
    p = rgb; HOLD(p);
    GTE_STORE(14,xy,0);
    GTE_READ(19,value);
    GTE_STORE(22,p,0);
    return value >> 2;
}

void gteSpecularFog(void *normal, void *color, int factor,
             int *rgb, int volatile count) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int n __asm__("$8");

    GTE_VERTEX(normal);
    GTE_RUN("mvmva 1, 1, 0, 3, 1");
    n = count; HOLD(n);
    do {
        GTE_OP("sqr 1");
        STEP(n);
    } while (n > 0);
    GTE_LOAD(6,color,0);
    GTE_WRITE(8,factor);
    GTE_RUN("cdp");
    GTE_STORE(22,rgb,0);
}

void gteSpecular(void *normal, void *color, int *rgb,
             int count) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int n __asm__("$8");

    GTE_VERTEX(normal);
    GTE_RUN("mvmva 1, 1, 0, 3, 1");
    n = count; HOLD(n);
    do {
        GTE_OP("sqr 1");
        STEP(n);
    } while (n > 0);
    GTE_LOAD(6,color,0);
    GTE_RUN("cc");
    GTE_STORE(22,rgb,0);
}
