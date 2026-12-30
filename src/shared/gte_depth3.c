#include "gte_io.h"

void gteDepthColors(const void *a, const void *b, const void *c, int depth,
                    void *volatile x, void *volatile y, void *volatile z) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register void *p __asm__("$8");
    register void *q __asm__("$9");
    register void *r __asm__("$10");
    GTE_LOAD(20, a, 0);
    GTE_LOAD(21, b, 0);
    GTE_LOAD(22, c, 0);
    GTE_LOAD(6, c, 0);
    GTE_WRITE(8, depth);
    GTE_RUN("dpct");
    p = x;
    q = y;
    r = z;
    __asm__("" : : "r"(p), "r"(q), "r"(r)); /* FAKE(asm): load all output pointers before storing */
    GTE_STORE(20, p, 0);
    GTE_STORE(21, q, 0);
    GTE_STORE(22, r, 0);
}
