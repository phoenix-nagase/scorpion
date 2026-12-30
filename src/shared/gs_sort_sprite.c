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
    R(Sprite *,spr,11) = input;
    R(OrderingTable *,table,13) = ot;
    R(u32,z,14) = depth;
    R(u32,flags,12);
    R(u32 *,packet,7);
    R(u32,tag,10);
    R(u32,a,2);
    R(u32,b,3);
    R(u32,c,4);
    R(u32,y,5);
    R(u32,blue,6);
    R(u32,green,8);
    R(u32,red,9);

    flags = spr->flags;
    if ((int)flags < 0 || !spr->width || !spr->height) return;
    c = 0xe1000200; K(c);
    tag = 0xff0000; K(tag);
    a = (flags >> 17) & 0x180; K(a);
    a |= c; K(a);
    c = (flags >> 23) & 0x60; K(c);
    tag |= 0xffff; K(tag);
    b = spr->page; K(b);
    packet = gGsPacket; K(packet);
    y = spr->y; K(y);
    b &= 31; K(b);
    b |= a; K(b);
    b |= c; K(b);
    a = spr->x; K(a);
    tag = (u32)packet & tag; K(tag);
    packet[1] = b;

    b = (u16)gGsOffsetX; K(b);
    c = (u16)gGsOffsetY; K(c);
    blue = spr->b; K(blue);
    green = spr->g; K(green);
    red = spr->r; K(red);
    a += b; K(a);
    y += c; K(y);
    a &= 0xffff; K(a);
    y <<= 16; K(y);
    packet[3] = a | y;

    a = flags >> 5; K(a);
    b = 0x2000000; K(b);
    a &= b; K(a);
    b = flags << 18; K(b);
    c = 0x1000000; K(c);
    b &= c; K(b);
    c = 0x64000000; K(c);
    b |= c; K(b);
    a |= b; K(a);
    blue <<= 16; K(blue);
    a |= blue; K(a);
    green <<= 8; K(green);
    a |= green; K(a);
    packet[2] = a | red;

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
