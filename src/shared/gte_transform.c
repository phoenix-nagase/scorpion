#include "gte_io.h"

void RotTrans(const void *v, int *out, int *flags) {
    int status;
    GTE_VERTEX(v);
    GTE_RUN("mvmva 1, 0, 0, 0, 0");
    GTE_MAC(out);
    GTE_STATUS(31, status);
    *flags = status;
}

void RotTransRaw(const void *v, int *out, int *flags) {
    int status;
    GTE_VERTEX(v);
    GTE_RUN("mvmva 0, 0, 0, 0, 0");
    GTE_MAC(out);
    GTE_STATUS(31, status);
    *flags = status;
}

void gteNormalLight(const void *v, int *out) {
    GTE_VERTEX(v);
    GTE_RUN("mvmva 1, 1, 0, 3, 1");
    GTE_RESULT(out);
}

void gteLightColor(const int *v, int *out) {
    GTE_VECTOR(v);
    GTE_RUN("mvmva 1, 2, 3, 1, 1");
    GTE_RESULT(out);
}

void gteModulateDepth(const int *v, const void *color, int depth, void *out) {
    GTE_VECTOR(v);
    GTE_LOAD(6, color, 0);
    GTE_WRITE(8, depth);
    GTE_RUN("dpcl");
    GTE_STORE(22, out, 0);
}

void gteDepthColor(const void *color, int depth, void *out) {
    GTE_LOAD(6, color, 0);
    GTE_WRITE(8, depth);
    GTE_RUN("dpcs");
    GTE_STORE(22, out, 0);
}
