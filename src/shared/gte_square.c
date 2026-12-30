#include "gte_io.h"

void gteInterpolateColor(const int *v, int depth, void *out) {
    GTE_VECTOR(v);
    GTE_WRITE(8, depth);
    GTE_RUN("intpl");
    GTE_STORE(22, out, 0);
}

int *gteSquareQ12(const int *v, int *dest) {
    register int *out __asm__("$5") = dest; /* FAKE(asm): retain the output argument */
    GTE_VECTOR(v);
    GTE_RUN("sqr 1");
    GTE_MAC(out);
    __asm__("" : "=r"(out) : "0"(out)); /* FAKE(asm): return the pointer after writing the result */
    return out;
}

int *gteSquare(const int *v, int *dest) {
    register int *out __asm__("$5") = dest; /* FAKE(asm): retain the output argument */
    GTE_VECTOR(v);
    GTE_RUN("sqr 0");
    GTE_MAC(out);
    __asm__("" : "=r"(out) : "0"(out)); /* FAKE(asm): return the pointer after writing the result */
    return out;
}

void gteNormalColor(const void *v, void *out) {
    GTE_VERTEX(v);
    GTE_RUN("ncs");
    GTE_STORE(22, out, 0);
}
