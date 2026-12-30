#include "types.h"

typedef struct { s16 xy[5][4]; } ChartAxes;
typedef struct {
    u8 r, g, b, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} ChartQuad;
extern ChartAxes gRatingAxes;
extern u8 gRatingQuads[], gAircraftRatings[], gVsDivider[];
extern int gVersusSelections[], gTintCounter, gVersusFlags;
extern void *gAimTable;

void SetPolyF4(void *);
void SetSemiTrans(void *, int);
void gsSortPolygon(void *, void *, int);

void drawVsRatings(int side) {
    ChartAxes axes;
    volatile int rows[6]; /* FAKE(expr): force field reload. */
    register int p __asm__("$19") = side; /* FAKE(asm): preserve register allocation */
    int cx;
    register int i __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register u8 *base __asm__("$23"); /* FAKE(asm): preserve register allocation */
    register int index __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register ChartAxes *vectors __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register u8 *ratings __asm__("$22"); /* FAKE(asm): preserve register allocation */
    register u8 *poly __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int pos __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int next __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int block __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int cy __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int row __asm__("$9"); /* FAKE(asm): preserve register allocation */
    register u8 *packet __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register ChartQuad *divider __asm__("$4"); /* FAKE(asm): preserve register allocation */

    axes = gRatingAxes;
    v = p * 288;
    cx = v - 176;
    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    v = p << 2;
    i = 0;
    base = gRatingQuads;
    v = *(int *)((char *)gVersusSelections + v);
    row = p * 15;
    rows[2] = row;
    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    vectors = &axes;
    ratings = gAircraftRatings;
    row = p * 15;
    index = v & 15;
    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    v = p * 120;
    rows[0] = v;
    rows[4] = row;
    for (; i < 5; i++) {
        pos = i * 3;
        row = rows[0];
        pos <<= 3;
        poly = (u8 *)(pos + (int)base);
        poly = (u8 *)(row + (int)poly);
        SetPolyF4(poly);
        SetSemiTrans(poly, 0);
        row = rows[0];
        v = gTintCounter;
        u = v & 31;
        pos += row;
        if (v & 32)
            v = (u ^ 31) + 224;
        else
            v = u + 224;
        gRatingQuads[4 + pos] = v;
        v = i << 1;
        row = rows[2];
        v += i;
        v = (row + v) << 3;
        u = v + (int)base;
        *(u8 *)(u + 6) = 0;
        gRatingQuads[5 + v] = 0;
        next = i + 1;
        if (i == 4)
            next = 0;

        u = i * 3;
        v = p * 15;
        offset = (v + u) << 3;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        u = vectors->xy[i][0];
        v = index * 5;
        v += (int)ratings;
        v = *(u8 *)(v + i);
        u *= v;
        __asm__("nop\n\tnop" : "=r"(u) : "0"(u)); /* FAKE(asm): retain padding after mflo */
        u /= 16;
        v = cx + u;
        *(s16 *)(gRatingQuads + 8 + offset) = v;

        u = i * 3;
        v = p * 15;
        offset = (v + u) << 3;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        u = vectors->xy[i][1];
        v = index * 5;
        v += (int)ratings;
        v = *(u8 *)(v + i);
        u *= v;
        __asm__("nop\n\tnop" : "=r"(u) : "0"(u)); /* FAKE(asm): retain padding after mflo */
        __asm__ volatile("" : : : "$9"); /* FAKE(asm): preserve load and argument order */
        row = 112;
        u /= 16;
        v = row + u;
        *(s16 *)(gRatingQuads + 10 + offset) = v;

        u = i * 3;
        v = p * 15;
        offset = (v + u) << 3;
        u = vectors->xy[next][0];
        v = index * 5;
        v += (int)ratings;
        v = *(u8 *)(v + next);
        u *= v;
        __asm__("nop\n\tnop" : "=r"(u) : "0"(u)); /* FAKE(asm): retain padding after mflo */
        u /= 16;
        v = cx + u;
        *(s16 *)(gRatingQuads + 12 + offset) = v;

        u = i * 3;
        v = p * 15;
        offset = (v + u) << 3;
        u = vectors->xy[next][1];
        v = index * 5;
        v += (int)ratings;
        v = *(u8 *)(v + next);
        u *= v;
        __asm__("nop\n\tnop" : "=r"(u) : "0"(u)); /* FAKE(asm): retain padding after mflo */
        __asm__ volatile("" : : : "$7"); /* FAKE(asm): preserve load and argument order */
        cy = 112;
        u /= 16;
        __asm__ volatile("" : : : "$9"); /* FAKE(asm): preserve load and argument order */
        row = 112;
        __asm__("" : "=r"(row) : "0"(row)); /* FAKE(asm): preserve load and argument order */
        v = row + u;
        *(s16 *)(gRatingQuads + 14 + offset) = v;

        offset = i * 3;
        row = rows[4];
        offset <<= 3;
        v = cx;
        block = row << 3;
        u = offset + block;
        packet = (u8 *)(u + (int)base);
        *(s16 *)(packet + 20) = v;
        *(s16 *)(gRatingQuads + 16 + u) = v;
        *(s16 *)(packet + 22) = cy;
        *(s16 *)(gRatingQuads + 18 + u) = cy;
        offset += (int)base;
        packet = gAimTable;
        offset = block + offset;
        gsSortPolygon((void *)offset, packet, 144);
    }
    SetPolyF4(gVsDivider);
    SetSemiTrans(gVsDivider, 1);
    if (gVersusFlags & 1) {
        v = gTintCounter;
        u = v & 15;
        if (v & 16)
            v = (u ^ 15) << 3;
        else
            v = u << 3;
        gVsDivider[6] = v;
    } else {
        gVsDivider[6] = 0;
    }
    divider = (ChartQuad *)(gVsDivider + 4);
    __asm__("" : "=r"(divider) : "0"(divider)); /* FAKE(asm): preserve load and argument order */
    divider->g = 0;
    divider->r = 0;
    divider->x2 = -3;
    divider->x0 = -3;
    divider->y1 = -240;
    divider->y0 = -240;
    divider->x3 = 2;
    divider->x1 = 2;
    divider->y3 = 239;
    divider->y2 = 239;
    packet = gAimTable;
    gsSortPolygon((u8 *)divider - 4, packet, 2044);
}
