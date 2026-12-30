#include "gte_io.h"

int RotTransPers(const void *v, int *xy, int *factor, int *flags) {
    int f, depth;
    GTE_VERTEX(v);
    GTE_RUN("rtps");
    GTE_STORE(14, xy, 0);
    GTE_STORE(8, factor, 0);
    GTE_STATUS(31, f);
    GTE_READ(19, depth);
    *flags = f;
    return depth >> 2;
}

int RotTransPers3(const void *a, const void *b, const void *c, int *xy0,
                 int *volatile xy1, int *volatile xy2, int *volatile factor, int *volatile flags) {
    /* FAKE(asm): keep the four outgoing buffers in SDK order */
    register int *p __asm__("$8");
    register int *q __asm__("$9");
    register int *r __asm__("$10");
    register int *s __asm__("$11");
    int f, depth;

    GTE_VERTICES(a, b, c);
    GTE_RUN("rtpt");
    p = xy1;
    q = xy2;
    r = factor;
    s = flags;
    __asm__("" : : "r"(p), "r"(q), "r"(r), "r"(s)); /* FAKE(asm): load all four pointers before storing */
    GTE_STORE(12, xy0, 0);
    GTE_STORE(13, p, 0);
    GTE_STORE(14, q, 0);
    GTE_STORE(8, r, 0);
    GTE_STATUS(31, f);
    GTE_READ(19, depth);
    *s = f;
    __asm__ volatile("# flags" ::: "memory"); /* FAKE(asm): write flags before returning depth */
    return depth >> 2;
}
