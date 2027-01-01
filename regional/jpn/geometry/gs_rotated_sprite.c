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
        /* FAKE(asm): preserve the independent coordinate and packet calculations */
#define R(n,i) register u32 n __asm__("$" #i)
#define K(x) __asm__ volatile("" : "=r"(x) : "0"(x))
        register u32 *packet __asm__("$4");
        register OrderingTable *ot __asm__("$5");
        R(zdepth,6);
        R(bits,2); R(page,3); R(buffer,7); R(x,8); R(y,9);
        R(cy,10); R(cx,11); R(dx,12); R(dy,13);
        extern u16 gGsBufferIndex, gGsClipBaseX[], gGsClipBaseY[];
        extern s16 gGsCenter, gGsCenterY;

        x = 0xe1000200; K(x);
        packet = out; K(packet);
        ot = table; K(ot);
        zdepth = depth; __asm__ volatile("" : : "r"(zdepth));
        buffer = 1; K(buffer);
        bits = gGsBufferIndex; K(bits);
        page = p->page; K(page);
        cx = gGsCenter; K(cx);
        y = p->y; K(y);
        cy = gGsCenterY; K(cy);
        buffer -= bits; K(buffer);
        buffer <<= 1; K(buffer);
        page &= 31; K(page);
        bits = (attr >> 17) & 0x180; K(bits);
        bits |= x; K(bits);
        page |= bits; K(page);
        bits = (attr >> 23) & 0x60; K(bits);
        page |= bits; K(page);
        x = p->x; K(x);
        dx = *(u16 *)((u8 *)gGsClipBaseX+buffer); K(dx);
        dy = *(u16 *)((u8 *)gGsClipBaseY+buffer); K(dy);
        bits = attr >> 5; K(bits);
        packet[1] = page;
        page = 0x2000000; K(page);
        bits &= page; K(bits);
        page = attr << 18; K(page);
        buffer = 0x1000000; K(buffer);
        page &= buffer; K(page);
        buffer = 0x64000000; K(buffer);
        page |= buffer; K(page);
        bits |= page; K(bits);
        y += cy; K(y);
        buffer = p->b; K(buffer);
        page = p->g; K(page);
        buffer <<= 16; K(buffer);
        bits |= buffer; K(bits);
        page <<= 8; K(page);
        bits |= page; K(bits);
        x += cx; K(x);
        x += dx; K(x);
        buffer = p->r; K(buffer);
        y += dy; K(y);
        packet[2] = bits | buffer;
        bits = p->mx; K(bits);
        buffer = 5; K(buffer);
        x -= bits; K(x);
        bits = p->my; K(bits);
        x &= 0xffff; K(x);
        y -= bits; K(y);
        y <<= 16; K(y);
        packet[3] = x | y;
        packet[4] = p->u | (p->v << 8) | ((u32)p->cy << 22) | ((p->cx << 12) & 0x3F0000);
        packet[5] = p->w | (p->h << 16);
        out = gsLinkPrimitive(packet, ot, zdepth, buffer);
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
