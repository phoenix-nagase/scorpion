#include "sprite.h"

void placeLoaderBorder(LoaderSprite *s, int slot) {
    switch (s->index) {
    case 0:
        s->actor.depth = 5;
        HIGH(s->actor.x) = 0;
        HIGH(s->actor.y) = 178;
        s->actor.scale = 0x4000;
        s->actor.angle = 0;
        break;
    case 1:
        s->actor.depth = 7;
        HIGH(s->actor.x) = 8;
        HIGH(s->actor.y) = 0;
        s->actor.scale = 0x3000;
        s->actor.angle = 0x400;
        break;
    case 2:
        s->actor.depth = 7;
        HIGH(s->actor.x) = 320;
        s->actor.scale = 0x2000;
        s->actor.flags = 2;
        HIGH(s->actor.y) = 0;
        s->actor.angle = 0x400;
        break;
    case 3:
        s->actor.depth = 5;
        HIGH(s->actor.x) = 0;
        HIGH(s->actor.y) = -32;
        s->actor.scale = 0x4400;
        s->actor.angle = 0;
        s->actor.flags = 2;
        break;
    }
}
