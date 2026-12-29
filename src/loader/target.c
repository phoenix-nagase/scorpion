#include "sprite.h"

extern int gLoaderFrameCount;
extern int gLoaderExiting;

extern int gLoaderSpeed, gLoaderDirection, gPlayerFlying, gLoaderScore;
extern s16 gPlayerX, gPlayerY;
int biosRandom(void);
int ratan2(int, int);
int abs(int);

void flyLoaderTarget(LoaderSprite *s, int slot) {
    int diff;
    s16 dx, dy;
    ActorTexture *textures;

    if (gLoaderExiting == 1)
        s->actor.tasks[2 + slot] = 9;
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.tasks[2 + slot]++;
        s->actor.depth = 20;
        s->actor.mx = s->actor.quads->texture->w >> 1;
        s->actor.my = s->actor.quads->texture->h >> 1;
        s->textures = s->actor.quads->texture;
        s->frame = 0;
        s->counter = 0;
        s->delay = 0;
        s->actor.hidden = 1;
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
        HIGH(s->actor.vx) %= 3;
        HIGH(s->actor.vy) %= 3;
        s->actor.vx += 0x10000 + (gLoaderSpeed << 14);
        s->actor.vy += 0x10000 + (gLoaderSpeed << 14);
        switch (gLoaderDirection) {
        case 0:
            HIGH(s->actor.y) = -32;
            s->actor.vx = 0;
            if (s->index)
                s->actor.angle = 0x400;
            else
                s->actor.angle = -0x600;
            break;
        case 1:
            HIGH(s->actor.x) = -32;
            s->actor.vy = 0;
            if (s->index)
                s->actor.angle = 0;
            else
                s->actor.angle = 0x600;
            break;
        case 2:
            HIGH(s->actor.y) = 208;
            s->actor.vx = 0;
            s->actor.vy = -s->actor.vy;
            if (s->index)
                s->actor.angle = 0xC00;
            else
                s->actor.angle = 0x200;
            break;
        default:
            HIGH(s->actor.x) = 352;
            s->actor.vx = -s->actor.vx;
            s->actor.vy = 0;
            if (s->index)
                s->actor.angle = 0;
            else
                s->actor.angle = -0x600;
            if (!s->index)
                s->actor.flags = 1;
            break;
        }
        if (!s->index)
            s->actor.angle -= 40;
        s->actor.scale = 0x1000;
        break;
    case 2:
        if ((unsigned)gLoaderFrameCount % 40 < 20)
            s->actor.angle += 8;
        else
            s->actor.angle -= 8;
        if (HIGH(s->actor.x) < -32 || HIGH(s->actor.y) < -32 ||
            HIGH(s->actor.x) > 352 || HIGH(s->actor.y) > 208) {
            s->actor.tasks[2 + slot] = 1;
            break;
        }
        if (s->index) {
            s->actor.angle &= 4095;
            s->timer = -ratan2(gPlayerX - HIGH(s->actor.x), gPlayerY - HIGH(s->actor.y)) + 1024;
            if (s->timer < 0)
                s->timer += 4096;
            diff = abs((s16)s->timer - s->actor.angle);
            if (diff >= 128) {
                if (diff < 2048) {
                    if (s->actor.angle > s->timer)
                        HIGH(s->actor.turnRate) = -3;
                    else
                        HIGH(s->actor.turnRate) = 3;
                } else if (s->actor.angle < s->timer)
                    HIGH(s->actor.turnRate) = -3;
                else
                    HIGH(s->actor.turnRate) = 3;
            } else {
                s->actor.turnRate = 0;
                s->actor.angle = s->timer;
            }
        }
        if ((unsigned)gLoaderFrameCount % 6 == 0) {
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
            case 3:
                s->actor.quads->texture = textures + 3;
                s->frame++;
                break;
            case 2:
            case 4:
                s->actor.quads->texture = textures + 2;
                s->frame++;
                break;
            case 5:
                s->actor.quads->texture = textures + 1;
                s->frame = 0;
                break;
            }
        }
        if (gPlayerFlying) {
            dx = abs(gPlayerX - (HIGH(s->actor.x) + s->actor.mx));
            dy = abs(gPlayerY - (HIGH(s->actor.y) + s->actor.my));
            if (dx + dy < 20) {
                gLoaderScore++;
                s->actor.tasks[2 + slot]++;
                s->frame = 0;
            }
        }
        break;
    case 3:
        HIGH(s->actor.turnRate) = -1;
        HIGH(s->actor.scaleRate) = 3;
        if ((unsigned)gLoaderFrameCount % 3 == 0) {
            textures = s->textures;
            switch (s->frame) {
            case 0:
                s->actor.quads->texture = textures + 2;
                s->frame++;
                break;
            case 1:
                s->actor.quads->texture = textures + 3;
                s->frame++;
                break;
            case 2:
                s->actor.quads->texture = textures + 4;
                HIGH(s->actor.scaleRate) = -2;
                HIGH(s->actor.turnRate) = 2;
                s->frame++;
                break;
            case 3:
                s->actor.quads->texture = textures + 5;
                s->frame++;
                break;
            case 4:
                s->actor.quads->texture = textures + 6;
                s->frame++;
                break;
            case 5:
                s->actor.quads->texture = textures + 7;
                s->frame++;
                break;
            case 6:
                s->actor.quads->texture = textures + 8;
                s->frame++;
                break;
            case 7:
                s->actor.hidden = 1;
                s->actor.quads->texture = textures;
                s->frame = 0;
                s->actor.scale = 0x1000;
                s->actor.scaleRate = 0;
                s->actor.turnRate = 0;
                s->actor.tasks[2 + slot]++;
                break;
            }
        }
        break;
    case 4:
        s->actor.tasks[2 + slot] = 1;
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
