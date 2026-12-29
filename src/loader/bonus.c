#include "sprite.h"

extern int gLoaderFrameCount;
extern int gLoaderExiting;

extern int gLoaderSpeed, gLoaderDirection, gTargetActive, gPlayerFlying, gLoaderScore;
extern s16 gPlayerX, gPlayerY;
int biosRandom(void);
int abs(int);

void flyLoaderBonus(LoaderSprite *s, int slot) {
    s16 dx, dy;
    ActorTexture *textures;

    if (gLoaderExiting == 1)
        s->actor.tasks[2 + slot] = 9;
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.depth = 20;
        s->actor.mx = s->actor.quads->texture->w >> 1;
        s->actor.my = s->actor.quads->texture->h >> 1;
        gTargetActive = 0;
        s->textures = s->actor.quads->texture;
        s->frame = 0;
        s->counter = 0;
        s->delay = 0;
        s->actor.hidden = 1;
        if (--s->index < 0)
            s->actor.tasks[2 + slot]++;
        break;
    case 1:
        s->actor.tasks[2 + slot]++;
        s->actor.hidden = 0;
        HIGH(s->actor.x) = biosRandom();
        HIGH(s->actor.y) = biosRandom();
        HIGH(s->actor.x) %= 240;
        HIGH(s->actor.y) %= 112;
        HIGH(s->actor.x) += 32;
        HIGH(s->actor.y) += 32;
        s->actor.vx = biosRandom();
        s->actor.vy = biosRandom();
        s->actor.vx <<= 3;
        s->actor.vy <<= 3;
        HIGH(s->actor.vx) %= 2;
        HIGH(s->actor.vy) %= 2;
        s->actor.vx += 0x10000 + (gLoaderSpeed << 14);
        s->actor.vy += 0x10000 + (gLoaderSpeed << 14);
        switch (gLoaderDirection) {
        case 0:
            HIGH(s->actor.y) = -32;
            s->actor.vx = 0;
            s->actor.angle = 0x400;
            break;
        case 1:
            HIGH(s->actor.x) = -32;
            s->actor.vy = 0;
            s->actor.angle = 0;
            break;
        case 2:
            HIGH(s->actor.y) = 208;
            s->actor.vx = 0;
            s->actor.vy = -s->actor.vy;
            s->actor.angle = 0xC00;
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
            s->actor.tasks[2 + slot] = 9;
            break;
        }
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
        if (gPlayerFlying) {
            dx = abs(gPlayerX - (HIGH(s->actor.x) + s->actor.mx));
            dy = abs(gPlayerY - (HIGH(s->actor.y) + s->actor.my));
            if (dx + dy < 20) {
                gLoaderScore += 5;
                s->actor.tasks[2 + slot]++;
                s->frame = 0;
            }
        }
        break;
    case 3:
        s->actor.vx *= 3;
        s->actor.vy *= 3;
        s->actor.tasks[2 + slot]++;
        break;
    case 4:
        if (!(gLoaderFrameCount & 1)) {
            textures = s->textures;
            switch (s->frame) {
            case 0:
                s->actor.quads->texture = textures + 2;
                s->frame++;
                break;
            case 1:
                s->actor.quads->texture = textures + 3;
                s->frame = 0;
                break;
            }
        }
        if (HIGH(s->actor.x) < -32 || HIGH(s->actor.y) < -32 ||
            HIGH(s->actor.x) > 352 || HIGH(s->actor.y) > 208) {
            s->actor.tasks[2 + slot] = 9;
            break;
        }
        break;
    case 9:
        gTargetActive = 0;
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
