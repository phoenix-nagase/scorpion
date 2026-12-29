#ifndef TITLE_SPRITE_H
#define TITLE_SPRITE_H

#include "types.h"
#include "gpu.h"
#include "title_object.h"

typedef struct {
    int attr;
    short x, y;
    u16 w, h, tpage;
    u8 u, v;
    u16 cx, cy;
    u8 r, g, b, pad;
    short mx, my, scaleX, scaleY;
    int rotation;
} TitleSprite;

typedef struct {
    int x, y;
    TitleSprite sprite;
} TitlePart;

#endif
