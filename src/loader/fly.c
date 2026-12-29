#include "sprite.h"

extern int gLoaderFrameCount;
extern int gLoaderExiting;

int biosRandom(void);
extern int gLoaderSpeed, gLoaderDirection;

void flyLoaderSprite(LoaderSprite *s, int slot) {
    ActorTexture *textures;
    if (gLoaderExiting == 1)
        s->actor.tasks[2 + slot] = 9;
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.depth = 0x7FFF;
        s->actor.mx = s->actor.quads->texture->w >> 1;
        s->actor.my = s->actor.quads->texture->h >> 1;
        s->textures = s->actor.quads->texture;
        s->frame = 0;
        s->counter = 0;
        s->delay = 0;
        s->actor.hidden = 1;
        s->actor.vx = 0x18000;
        s->actor.vy = 0x18000;
        if (--s->index < 0)
            s->actor.tasks[2 + slot]++;
        break;
    case 1:
        s->actor.tasks[2 + slot]++;
        s->actor.hidden = 0;
        HIGH(s->actor.x) = biosRandom();
        HIGH(s->actor.y) = biosRandom();
        HIGH(s->actor.x) %= 304;
        HIGH(s->actor.y) %= 176;
        s->actor.vx += 0x7000 + (gLoaderSpeed << 13);
        s->actor.vy += 0x7000 + (gLoaderSpeed << 13);
        switch (gLoaderDirection) {
        case 0:
            HIGH(s->actor.y) = 208;
            s->actor.vx = 0;
            s->actor.vy = -s->actor.vy;
            s->actor.angle = 0xC00;
            break;
        case 2:
            HIGH(s->actor.y) = -32;
            s->actor.vx = 0;
            s->actor.angle = 0x400;
            break;
        case 3:
            HIGH(s->actor.x) = -32;
            s->actor.vy = 0;
            s->actor.angle = 0;
            break;
        default:
            HIGH(s->actor.x) = 352;
            s->actor.vx = -s->actor.vx;
            s->actor.vy = 0;
            s->actor.angle = 0;
            s->actor.flags = 1;
            break;
        }
        s->actor.scale = 0x1000;
        break;
    case 2:
        if (HIGH(s->actor.x) < -32 || HIGH(s->actor.y) < -32 ||
            HIGH(s->actor.x) > 352 || HIGH(s->actor.y) > 208) {
            s->actor.tasks[2 + slot] = 1;
            break;
        }
        if (!(gLoaderFrameCount & 7)) {
            textures = s->textures;
            switch (s->frame) {
            case 0:
                s->actor.quads->texture = textures;
                s->frame++;
                break;
            case 1:
                s->actor.quads->texture = textures + 1;
                s->frame++;
                break;
            case 2:
                s->actor.quads->texture = textures + 2;
                s->frame++;
                break;
            case 3:
                s->actor.quads->texture = textures + 1;
                s->frame = 0;
                break;
            }
        }
        break;
    case 9:
        s->actor.tasks[2 + slot]++;
        s->actor.turnRate = 0;
        HIGH(s->actor.scaleRate) = -2;
        s->actor.vx = 0;
        s->actor.vy = 0;
        break;
    case 10:
        if (s->actor.scale < 0)
            removeLoaderActor(&s->actor);
        break;
    }
}
