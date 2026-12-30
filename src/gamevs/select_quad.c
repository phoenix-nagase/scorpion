#include "types.h"

typedef struct {
    int attr, pad;
    s16 x, y;
    u16 tpage;
    u8 u, v;
    u16 w, h;
    u8 r, g, b, pad17;
    s16 mx, my, scaleX, scaleY;
    int rotate;
} SelectQuad;
int GetTPage(int, int, int, int);

void initSelectQuad(SelectQuad *q, int a, int b, int x, int top, int width, int height) {
    register int y __asm__("$2") = top; /* FAKE(asm): preserve register allocation */
    register int w __asm__("$19") = width; /* FAKE(asm): preserve register allocation */
    register int h __asm__("$20") = height; /* FAKE(asm): preserve register allocation */
    register int u __asm__("$17") = a; /* FAKE(asm): preserve register allocation */
    register int v __asm__("$18") = b; /* FAKE(asm): preserve register allocation */
    register int tu __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int tv __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int zero1 __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int zero2 __asm__("$5"); /* FAKE(asm): preserve register allocation */

    q->attr = 0;
    q->x = x;
    zero1 = 0;
    zero2 = 0;
    tu = u;
    tv = v;
    __asm__("" : "=r"(zero1), "=r"(zero2), "=r"(tv) : "0"(zero1), "1"(zero2), "2"(tv)); /* FAKE(asm): preserve load and argument order */
    q->y = y;
    q->tpage = GetTPage(zero1, zero2, tu, tv);
    q->u = (u & 63) << 2;
    q->v = v;
    q->w = w;
    q->h = h;
    q->rotate = 0;
    q->mx = 0;
    q->my = 0;
    q->scaleX = 8192;
    q->scaleY = 8192;
    q->b = 128;
    q->g = 128;
    q->r = 128;
}
