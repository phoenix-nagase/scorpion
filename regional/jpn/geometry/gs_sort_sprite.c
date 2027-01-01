#include "gs_ordering.h"

typedef struct {
    int flags;
    u16 x, y, width, height, page;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
} Sprite;

/* FAKE(asm): keep the packet fields live across the coordinate loads */
#define R(t,n,i) register t n __asm__("$" #i)
#define K(x) __asm__ volatile("" : "=r"(x) : "0"(x))

void GsSortSprite(Sprite *input, OrderingTable *ot, u32 depth) {
    R(Sprite *,spr,13) = input;
    R(OrderingTable *,table,15) = ot;
    R(u32,z,24) = depth;
    R(u32,flags,14);
    R(u32 *,packet,7);
    R(u32,tag,8);
    R(u32,a,2);
    R(u32,b,3);
    R(u32,c,4);
    R(u32,x,5);
    R(u32,y,6);
    R(u32,cy,9);
    R(u32,dy,10);
    R(u32,cx,11);
    R(u32,dx,12);
    extern u16 gGsBufferIndex, gGsCenter, gGsCenterY, gGsClipBaseX[], gGsClipBaseY[];

    flags = spr->flags;
    if ((int)flags < 0 || !spr->width || !spr->height) return;
    x = 0xe1000200; K(x);
    tag = 0xff0000; K(tag);
    c = 1; K(c);
    tag |= 0xffff; K(tag);
    a = gGsBufferIndex; K(a);
    b = spr->page; K(b);
    packet = gGsPacket; K(packet);
    cx = gGsCenter; K(cx);
    y = spr->y; K(y);
    cy = gGsCenterY; K(cy);
    c -= a; K(c);
    c <<= 1; K(c);
    b &= 31; K(b);
    a = (flags >> 17) & 0x180; K(a);
    a |= x; K(a);
    b |= a; K(b);
    a = (flags >> 23) & 0x60; K(a);
    b |= a; K(b);
    x = spr->x; K(x);
    dx = *(u16 *)((u8 *)gGsClipBaseX+c); K(dx);
    dy = *(u16 *)((u8 *)gGsClipBaseY+c); K(dy);
    a = flags >> 5; K(a);
    packet[1] = b;
    b = 0x2000000; K(b);
    a &= b; K(a);
    b = flags << 18; K(b);
    c = 0x1000000; K(c);
    b &= c; K(b);
    c = 0x64000000; K(c);
    b |= c; K(b);
    a |= b; K(a);
    y += cy; K(y);
    tag = (u32)packet & tag; K(tag);
    c = spr->b; K(c);
    b = spr->g; K(b);
    c <<= 16; K(c);
    a |= c; K(a);
    b <<= 8; K(b);
    a |= b; K(a);
    x += cx; K(x);
    x += dx; K(x);
    y += dy; K(y);
    x &= 0xffff; K(x);
    y <<= 16; K(y);
    c = spr->r; K(c);
    packet[3] = x | y;
    packet[2] = a | c;

    b = spr->v; K(b);
    a = spr->u; K(a);
    c = spr->cy; K(c);
    b <<= 8; K(b);
    a |= b; K(a);
    c <<= 22; K(c);
    a |= c; K(a);
    b = spr->cx; K(b);
    c = 0x3f0000; K(c);
    b <<= 12; K(b);
    b &= c; K(b);
    packet[4] = a | b;
    a = spr->height; K(a);
    b = spr->width; K(b);
    a <<= 16; K(a);
    b |= a; K(b); packet[5] = b;

    b = z & 0xffff; K(b);
    b <<= 2; K(b);
    c = (u32)table->tags; K(c);
    a = table->offset; K(a);
    b += c; K(b);
    a <<= 2; K(a);
    b -= a; K(b);
    a = *(u32 *)b; K(a);
    c = 0x5000000; K(c);
    packet[0] = a + c;
    packet += 6; K(packet);
    *(u32 *)b = tag;
    gGsPacket = packet;
}
