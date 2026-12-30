#include "gte_io.h"

void gteLoadVertex0(const void *v) {
    GTE_LOAD(0, v, 0);
    GTE_LOAD(1, v, 4);
}

void gteLoadVertex1(const void *v) {
    GTE_LOAD(2, v, 0);
    GTE_LOAD(3, v, 4);
}

void gteLoadVertex2(const void *v) {
    GTE_LOAD(4, v, 0);
    GTE_LOAD(5, v, 4);
}

void gteLoadVertices(const void *a, const void *b, const void *c) {
    GTE_LOAD(0, a, 0);
    GTE_LOAD(1, a, 4);
    GTE_LOAD(2, b, 0);
    GTE_LOAD(3, b, 4);
    GTE_LOAD(4, c, 0);
    GTE_LOAD(5, c, 4);
}

void gteLoadColor(const void *a) {
    GTE_LOAD(6, a, 0);
}

void gteLoadColors(const void *a, const void *b, const void *c) {
    GTE_LOAD(20, a, 0);
    GTE_LOAD(21, b, 0);
    GTE_LOAD(22, c, 0);
}

void gteSetVector(int a, int b, int c) {
    GTE_WRITE(9, a);
    GTE_WRITE(10, b);
    GTE_WRITE(11, c);
}

void gteSetFactor(int a) {
    GTE_WRITE(8, a);
}

void setGteBackground(unsigned a, unsigned b, unsigned c) {
    a <<= 4;
    b <<= 4;
    c <<= 4;
    GTE_CONTROL(13, a);
    GTE_CONTROL(14, b);
    GTE_CONTROL(15, c);
}

void gteSetFarColor(unsigned a, unsigned b, unsigned c) {
    a <<= 4;
    b <<= 4;
    c <<= 4;
    GTE_CONTROL(21, a);
    GTE_CONTROL(22, b);
    GTE_CONTROL(23, c);
}

void gteSetDepths(int a, int b, int c) {
    GTE_WRITE(17, a);
    GTE_WRITE(18, b);
    GTE_WRITE(19, c);
}

void gteSetAllDepths(int a, int b, int c, int d) {
    GTE_WRITE(16, a);
    GTE_WRITE(17, b);
    GTE_WRITE(18, c);
    GTE_WRITE(19, d);
}

void gteSetScreenPoints(int a, int b, int c) {
    GTE_WRITE(12, a);
    GTE_WRITE(13, b);
    GTE_WRITE(14, c);
}

void gteSetRotationDiagonal(int a, int b, int c) {
    GTE_CONTROL(0, a);
    GTE_CONTROL(2, b);
    GTE_CONTROL(4, c);
}

void gteSetAccumulators(int a, int b, int c) {
    GTE_WRITE(25, a);
    GTE_WRITE(26, b);
    GTE_WRITE(27, c);
}

void gteSetLeadingInput(int a) {
    GTE_WRITE(30, a);
}

void gsSetGeometryOffset(unsigned a, unsigned b) {
    a <<= 16;
    b <<= 16;
    GTE_CONTROL(24, a);
    GTE_CONTROL(25, b);
}

void gsSetGeometryScreen(int a) {
    GTE_CONTROL(26, a);
}

void gteSetDepthSlope(int a) {
    GTE_CONTROL(27, a);
}

void gteSetDepthOffset(int a) {
    GTE_CONTROL(28, a);
}

int gteGetOrderDepth(void) {
    int result;
    GTE_READ(7, result);
    return result;
}

int gteGetFactor(void) {
    int result;
    GTE_READ(8, result);
    return result;
}

void gteStoreVector(void *a, void *b, void *c) {
    GTE_STORE(9, a, 0);
    GTE_STORE(10, b, 0);
    GTE_STORE(11, c, 0);
}

void gteStoreDepth(void *a) {
    GTE_STORE(19, a, 0);
}

void gsReadDepth3(void *a, void *b, void *c) {
    GTE_STORE(17, a, 0);
    GTE_STORE(18, b, 0);
    GTE_STORE(19, c, 0);
}

void gsReadDepth4(void *a, void *b, void *c, void *d) {
    GTE_STORE(16, a, 0);
    GTE_STORE(17, b, 0);
    GTE_STORE(18, c, 0);
    GTE_STORE(19, d, 0);
}

void gteStoreScreenPoints(void *a, void *b, void *c) {
    GTE_STORE(12, a, 0);
    GTE_STORE(13, b, 0);
    GTE_STORE(14, c, 0);
}

void gteStoreColors(void *a, void *b, void *c) {
    GTE_STORE(20, a, 0);
    GTE_STORE(21, b, 0);
    GTE_STORE(22, c, 0);
}

int gteGetArea(void) {
    int result;
    GTE_READ(24, result);
    return result;
}

void gteStoreAccumulators(void *a, void *b, void *c) {
    GTE_STORE(25, a, 0);
    GTE_STORE(26, b, 0);
    GTE_STORE(27, c, 0);
}

void gteUnpackColor(int *rgb) {
    register unsigned color __asm__("$8"); /* FAKE(asm): keep the packed color in t0 */
    register unsigned component __asm__("$9");
    GTE_READ(29, color);
    __asm__ volatile("nop"); /* FAKE(asm): coprocessor transfer delay */
    component = color & 31;
    rgb[0] = component;
    component = color & 0x3e0;
    __asm__("" : "=r"(component) : "0"(component)); /* FAKE(asm): mask before shifting */
    component >>= 5;
    rgb[1] = component;
    component = color & 0x7c00;
    __asm__("" : "=r"(component) : "0"(component)); /* FAKE(asm): mask before shifting */
    component >>= 10;
    rgb[2] = component;
    __asm__ volatile("# output" ::: "memory"); /* FAKE(asm): finish stores before returning */
}

int gteGetLeadingCount(void) {
    int result;
    GTE_READ(31, result);
    return result;
}

int gteGetFlags(void) {
    int result;
    GTE_STATUS(31, result);
    return result;
}

void gteGetOffset(int *x, int *y) {
    register int ox __asm__("$8"); /* FAKE(asm): hold both offset registers */
    register int oy __asm__("$9");
    GTE_STATUS(24, ox);
    GTE_STATUS(25, oy);
    ox >>= 16;
    oy >>= 16;
    __asm__("" : : "r"(ox), "r"(oy)); /* FAKE(asm): shift both before storing */
    *x = ox;
    *y = oy;
    __asm__ volatile("# output" ::: "memory"); /* FAKE(asm): finish stores before returning */
}

int gteGetScreen(void) {
    int result;
    GTE_STATUS(26, result);
    return result;
}
