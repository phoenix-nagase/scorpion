#include "launcher.h"

typedef struct {
    u32 tag;
    u8 red, green, blue, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprite;

extern Sprite gSprites[3][2];
extern DrawMode gPages[3][2];
extern int gFade, gFadeOut;

#define COLOR(n) COLORP(gSprites[n])
#define COLORP(p) \
    p[gBufferIndex].red = level; \
    p[gBufferIndex].green = level; \
    p[gBufferIndex].blue = level

#define QUEUEP(n,p) \
    AddPrim(gOrderingCursor, (void *)(gBufferIndex * 20 + (u32)p)); \
    AddPrim(gOrderingCursor, &gPages[n][gBufferIndex])
