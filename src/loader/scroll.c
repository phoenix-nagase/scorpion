#include "sprite.h"

extern int gLoaderFrameCount;
extern int gLoaderExiting;

void spinLoaderSprite(LoaderSprite *s, int slot) {
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.tasks[2 + slot]++;
        s->actor.mx = 2;
        s->actor.my = 2;
        HIGH(s->actor.x) = 64;
        HIGH(s->actor.y) = 72;
        s->actor.scale = 0x1000;
        s->actor.vx = 0x20000;
        s->actor.vy = 0;
        s->actor.turnRate = 0x20000;
        s->actor.depth = 1;
        s->actor.angle = s->index * 0xE00 - 0x400;
        s->timer = s->index * 8 + 16;
        break;
    case 1:
        if (--s->timer <= 0) {
            s->actor.vx = 0;
            s->actor.turnRate = 0;
            s->actor.tasks[2 + slot]++;
        }
        break;
    case 2:
        break;
    }
}

void scrollLoaderSprite(LoaderSprite *s, int slot) {
    ActorTexture *textures;

    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.tasks[2 + slot]++;
        HIGH(s->actor.x) = -32;
        HIGH(s->actor.y) = 163;
        s->actor.scale = 0x1000;
        s->actor.angle = 0;
        s->actor.vx = s->index;
        s->actor.vy = 0;
        s->actor.depth = 1;
        s->textures = s->actor.quads->texture;
        s->frame = 0;
        s->counter = 0;
        s->delay = 0;
        break;
    case 1:
        if (!(gLoaderFrameCount & 3)) {
            textures = s->textures;
            switch (s->frame) {
            case 0:
                s->actor.quads->texture = textures;
                s->frame++;
                break;
            case 1:
                s->actor.quads->texture = textures + 1;
                s->frame = 0;
                break;
            }
        }
        if (gLoaderExiting == 1)
            removeLoaderActor(&s->actor);
        break;
    }
}
