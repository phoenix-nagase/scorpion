#ifndef LOADER_SPRITE_H
#define LOADER_SPRITE_H

#include "actor.h"

typedef struct {
    LoaderActor actor;
    int index, timer, dx, dy;
    ActorTexture *textures;
    int frame, counter, delay;
} LoaderSprite;

#define HIGH(n) (((s16 *)&(n))[1])

#endif
