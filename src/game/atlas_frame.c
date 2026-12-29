#include "types.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b, pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} HudSprite;
typedef struct { u8 pad[0x28]; int frame, prev; u8 pad30[0x18]; HudSprite sprite; } AtlasSprite;
typedef struct { u16 tpage, u, v, w, h, cx, cy; } AtlasFrame;
extern AtlasFrame gAtlasFrames[];

#define FRAME (*(AtlasFrame *)((char *)gAtlasFrames + value))

void applyAtlasFrame(AtlasSprite *obj) {
    volatile int pad[4]; /* FAKE(pad): preserve the frame */
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int index __asm__("$3");
    value = obj->frame;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    index = obj->frame;
    obj->prev = value;
    value = index * 14;
    value = FRAME.tpage;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    index = obj->frame;
    obj->sprite.tpage = value;
    value = index * 14;
    value = (u8)FRAME.u;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    index = obj->frame;
    obj->sprite.u = value;
    value = index * 14;
    value = (u8)FRAME.v;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    index = obj->frame;
    obj->sprite.v = value;
    value = index * 14;
    value = FRAME.w;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    index = obj->frame;
    obj->sprite.w = value;
    obj->sprite.mx = (unsigned)value >> 1;
    value = index * 14;
    value = FRAME.h;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    index = obj->frame;
    obj->sprite.h = value;
    obj->sprite.my = (unsigned)value >> 1;
    value = index * 14;
    value = FRAME.cx;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    index = obj->frame;
    obj->sprite.cx = value;
    value = index * 14;
    value = FRAME.cy;
    obj->sprite.cy = value;
}
