#include "gs_ordering.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

typedef struct {
    u32 attr;
    s16 x, y;
    u16 w, h, page;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b, pad;
    s16 mx, my, sx, sy;
    int angle;
} GsRotatedSprite;

extern GsAxisMatrix gGsIdentityMatrix;
void buildViewRotation(s16 *, GsAxisMatrix *);
void gteScaleColumns(GsAxisMatrix *, int *);
int gteGetScreen(void);
void TransMatrix(GsAxisMatrix *, int *);
void gsLoadRotation(GsAxisMatrix *);
void SetTransMatrix(GsAxisMatrix *);
void gteProjectFour(s16 *, s16 *, s16 *, s16 *, int *, int *, int *, int *, int *, int *);

void gsSortRotatedSprite(GsRotatedSprite *p, OrderingTable *table, u16 depth) {
    u32 attr = p->attr;
    u32 *out;
    int simple, force;
    GsAxisMatrix m;
    s16 angle[4];
    int v[4];
    s16 a[4], b[4], c[4], d[4];
    int x0, x1, x2, x3, z, flag;
    u8 u0, v0, v1, u1;

    if ((int)attr < 0 || !p->w || !p->h)
        return;
    out = gGsPacket;
    force = (attr >> 27) & 1;
    simple = *(int *)&p->sx == 0x10001000 && !p->angle && !(attr & 0xC00000);
    /* Use a native rectangle if the sprite needs no matrix or UV flips. */
    if (force | simple) {
        u32 page = p->page & 31;
        register int x __asm__("$8") = p->x; /* FAKE(asm): keep the unscaled X in t0 */
        int y = p->y;
        u32 mode = 0xE1000200 | ((attr >> 17) & 0x180);
        out[1] = page | mode | ((attr >> 23) & 0x60);
        {
            register u32 blend __asm__("$3") = attr >> 5; /* FAKE(asm): reuse v1 for blend mode */
            u32 mask = 0x2000000;
            u32 semi = blend & mask;
            u32 raw = (attr << 18) & 0x1000000;
            u32 command = 0x64000000;
            u32 color = semi | (raw | command) | (p->b << 16) | (p->g << 8) | p->r;
            int xx = x + (u16)gGsOffsetX;
            *(volatile u32 *)&out[2] = color; /* FAKE(expr): preserve the packet store order */
            {
                int yy = y + (u16)gGsOffsetY;
                int my = p->my;
                int mx = p->mx;
                int top = yy - my;
                int left = xx - mx;
                out[3] = (left & 0xFFFF) | ((u32)top << 16);
            }
        }
        out[4] = p->u | (p->v << 8) | ((u32)p->cy << 22) | ((p->cx << 12) & 0x3F0000);
        out[5] = p->w | (p->h << 16);
        out = gsLinkPrimitive(out, table, depth, 5);
    } else {
        /* Apply scale and rotation around the sprite origin, then draw a textured quad. */
        if (!p->angle) {
            m = gGsIdentityMatrix;
        } else {
            angle[1] = angle[0] = 0;
            angle[2] = p->angle / 360;
            buildViewRotation(angle, &m);
        }
        if (*(int *)&p->sx != 0x10001000) {
            v[0] = p->sx;
            v[1] = p->sy;
            v[2] = 0;
            gteScaleColumns(&m, v);
        }
        v[0] = p->x;
        v[1] = p->y;
        v[2] = gteGetScreen();
        TransMatrix(&m, v);
        gsLoadRotation(&m);
        SetTransMatrix(&m);
        {
            int x = -p->mx;
            int y = -p->my;
            a[0] = x;
            a[1] = y;
        }
        a[2] = 0;
        b[0] = a[0] + p->w;
        b[1] = a[1];
        b[2] = 0;
        c[0] = a[0];
        c[1] = a[1] + p->h;
        c[2] = 0;
        d[0] = a[0] + p->w;
        d[1] = a[1] + p->h;
        d[2] = 0;
        gteProjectFour(a, b, c, d, &x0, &x1, &x2, &x3, &z, &flag);
        if (attr & 0x800000) {
            u0 = p->u + p->w - 1;
            u1 = p->u;
        } else {
            u0 = p->u;
            u1 = p->u + p->w - 1;
        }
        if (attr & 0x400000) {
            v0 = p->v + p->h - 1;
            v1 = p->v;
        } else {
            v0 = p->v;
            v1 = p->v + p->h - 1;
        }
        {
            u32 semi = (attr >> 5) & 0x2000000;
            u32 raw = (attr << 18) & 0x1000000;
            u32 command = 0x2C000000;
            out[1] = semi | (raw | command) | (p->b << 16) | (p->g << 8) | p->r;
        }
        out[2] = x0;
        out[3] = u0 | (v0 << 8) | ((u32)p->cy << 22) | ((p->cx << 12) & 0x3F0000);
        out[4] = x1;
        out[5] = u1 | (v0 << 8) | ((p->page & 31) << 16) | ((attr >> 1) & 0x1800000) | ((attr >> 7) & 0x600000);
        out[6] = x2;
        out[7] = u0 | (v1 << 8);
        out[8] = x3;
        out[9] = u1 | (v1 << 8);
        out = gsLinkPrimitive(out, table, depth, 9);
    }
    gGsPacket = out;
}
