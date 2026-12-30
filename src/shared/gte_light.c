#include "gte_io.h"

void gteNormalColors(const void *a, const void *b, const void *c, void *out,
                     void *volatile x, void *volatile y) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register void *p __asm__("$8");
    register void *q __asm__("$9");
    GTE_VERTICES(a, b, c);
    GTE_RUN("nct");
    p = x;
    q = y;
    __asm__("" : : "r"(p), "r"(q)); /* FAKE(asm): load all output pointers before storing */
    GTE_STORE(20, out, 0);
    GTE_STORE(21, p, 0);
    GTE_STORE(22, q, 0);
}

void gsFogOne(const void *v, const void *color, int depth, void *out) {
    GTE_VERTEX(v);
    GTE_LOAD(6, color, 0);
    GTE_WRITE(8, depth);
    GTE_RUN("ncds");
    GTE_STORE(22, out, 0);
}

void gsFogThree(const void *a, const void *b, const void *c, const void *color, int depth,
                void *volatile x, void *volatile y, void *volatile z) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register void *p __asm__("$8");
    register void *q __asm__("$9");
    register void *r __asm__("$10");
    GTE_VERTICES(a, b, c);
    GTE_LOAD(6, color, 0);
    GTE_LOAD_WORD(8, depth);
    GTE_RUN("ncdt");
    p = x;
    q = y;
    r = z;
    __asm__("" : : "r"(p), "r"(q), "r"(r)); /* FAKE(asm): load all output pointers before storing */
    GTE_STORE(20, p, 0);
    GTE_STORE(21, q, 0);
    GTE_STORE(22, r, 0);
}

void gsLightOne(const void *v, const void *color, void *out) {
    GTE_VERTEX(v);
    GTE_LOAD(6, color, 0);
    GTE_RUN("nccs");
    GTE_STORE(22, out, 0);
}

void gsLightThree(const void *a, const void *b, const void *c, const void *color,
                  void *volatile x, void *volatile y, void *volatile z) {
    /* FAKE(asm): preserve the SDK transfer registers */
    register void *p __asm__("$8");
    register void *q __asm__("$9");
    register void *r __asm__("$10");
    GTE_VERTICES(a, b, c);
    GTE_LOAD(6, color, 0);
    GTE_RUN("ncct");
    p = x;
    q = y;
    r = z;
    __asm__("" : : "r"(p), "r"(q), "r"(r)); /* FAKE(asm): load all output pointers before storing */
    GTE_STORE(20, p, 0);
    GTE_STORE(21, q, 0);
    GTE_STORE(22, r, 0);
}
