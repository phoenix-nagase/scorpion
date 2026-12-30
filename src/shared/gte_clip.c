#include "gte_io.h"

#define HOLD(x) __asm__ volatile("" : "=r"(x) : "0"(x))
#define WRITTEN() __asm__ volatile("" ::: "memory")
#define DELAY() GTE_OP("nop")
#define STEP(n) __asm__ volatile("addi %0, %0, -1" : "=r"(n) : "0"(n))

int gteClip3(void *a, void *b, void *c,
             int *xy0, int *volatile xy1, int *volatile xy2,
             int *volatile fog, int *volatile depth, int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int result __asm__("$2");
    register int status __asm__("$2");
    register int z __asm__("$8");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = flags;
    HOLD(p);
    GTE_STATUS(31,status);
    DELAY();
    GTE_OP("nclip");
    *p = status;
    WRITTEN();
    DELAY();
    p = xy1; HOLD(p);
    q = xy2; HOLD(q);
    r = fog; HOLD(r);
    GTE_READ(24,result);
    DELAY();
    if (result > 0) {
        GTE_STORE(12,xy0,0);
        GTE_STORE(13,p,0);
        GTE_STORE(14,q,0);
        GTE_STORE(8,r,0);
        GTE_READ(19,z);
        q = depth; HOLD(q);
        z >>= 2; HOLD(z);
        *q = z;
        WRITTEN();
    }
    return result;
}

int gteClip4(void *a, void *b, void *c,
             void *d, int *volatile xy0, int *volatile xy1,
             int *volatile xy2, int *volatile xy3, int *volatile fog,
             int *volatile depth, int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int result __asm__("$2");
    register int status __asm__("$3");
    register int z __asm__("$12");
    register int *t __asm__("$11");
    register int extra __asm__("$2");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = flags;
    HOLD(p);
    GTE_STATUS(31,status);
    DELAY();
    GTE_OP("nclip");
    *p = status;
    WRITTEN();
    DELAY();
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
        r = depth; HOLD(r);
        t = flags; HOLD(t);
        GTE_STORE(14,p,0);
        GTE_READ(19,z);
        GTE_STORE(8,q,0);
        GTE_STATUS(31,extra);
        z >>= 2; HOLD(z);
        *r = z; WRITTEN();
        extra |= status; HOLD(extra);
        *t = extra; WRITTEN();
        result = extra;
    }
    return result;
}

int gsProjectTriangle(void *a, void *b, void *c,
             int *xy0, int *volatile xy1, int *volatile xy2,
             int *volatile fog, int *volatile depth, int *volatile flags) {
    /* FAKE(asm): pin SDK result and argument registers across GTE operations */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int result __asm__("$2");
    register int status __asm__("$9");
    register int z __asm__("$8");

    GTE_VERTICES(a,b,c);
    GTE_RUN("rtpt");
    p = flags;
    HOLD(p);
    GTE_STATUS(31,status);
    DELAY();
    *p = status;
    WRITTEN();
    GTE_OP("nclip");
    p = xy1; HOLD(p);
    q = xy2; HOLD(q);
    r = fog; HOLD(r);
    GTE_READ(24,result);
    DELAY();
    if (result > 0) {
        GTE_STORE(12,xy0,0);
        GTE_STORE(13,p,0);
        GTE_STORE(14,q,0);
        GTE_STORE(8,r,0);
        GTE_RUN("avsz3");
        q = depth; HOLD(q);
        GTE_READ(7,z);
        DELAY();
        *q = z;
        WRITTEN();
    }
    return result;
}
