#include "sprite.h"

extern int gLoaderFrameCount;
extern int gLoaderExiting;

extern u8 gFlightButtonSeparator[], gFlightReady[], gFlightStart[];
extern u16 gLoaderPressed;
extern struct { u16 buttons; } gLoaderHeld;
extern int gPlayerFlying, gTargetActive;
extern s16 gTargetX, gTargetY, gPlayerX, gPlayerY;
extern u8 gFlightMode0Label0[];
extern u8 gFlightMode0Label1[];
extern u8 gFlightMode0Label2[];
extern u8 gFlightMode0Label3[];
extern u8 gFlightMode1Label0[];
extern u8 gFlightMode1Label1[];
extern u8 gFlightMode1Label2[];
extern u8 gFlightMode1Label3[];
extern u8 gFlightMode2Label0[];
extern u8 gFlightMode2Label1[];
extern u8 gFlightMode2Label2[];
extern u8 gFlightMode2Label3[];

s16 addLoaderText(u16, u16, u8 *);
void addLoaderButton(u16, u16, int);
int rcos(int);
int rsin(int);
int abs(int);

void flyLoaderPlayer(LoaderSprite *s, int slot) {
    /* FAKE(asm): the two control modes cache the pad pointer in distinct registers. */
    register u16 *rotate __asm__("$3");
    u16 *steer;
    /* FAKE(asm): retain the shared speed constant. */
    register int speed __asm__("$2");
    int diff;
    s16 dx, dy;
    ActorTexture *textures;

    addLoaderButton(216, 9, 0x8000);
    addLoaderButton(212, 19, 1);
    addLoaderText(208, 11, gFlightButtonSeparator);
    addLoaderButton(278, 5, 0x20);
    addLoaderButton(276, 19, 2);
    addLoaderText(272, 11, gFlightButtonSeparator);
    switch (s->index) {
    case 0:
        addLoaderText(192, 8, gFlightMode0Label0);
        addLoaderText(192, 16, gFlightMode0Label1);
        addLoaderText(256, 8, gFlightMode0Label2);
        addLoaderText(256, 16, gFlightMode0Label3);
        break;
    case 1:
        addLoaderText(192, 8, gFlightMode1Label0);
        addLoaderText(192, 16, gFlightMode1Label1);
        addLoaderText(256, 8, gFlightMode1Label2);
        addLoaderText(256, 16, gFlightMode1Label3);
        break;
    default:
        addLoaderText(192, 8, gFlightMode2Label0);
        addLoaderText(192, 16, gFlightMode2Label1);
        addLoaderText(256, 8, gFlightMode2Label2);
        addLoaderText(256, 16, gFlightMode2Label3);
        break;
    }
    if (gLoaderExiting == 1)
        s->actor.tasks[2 + slot] = 9;
    if (gLoaderPressed & 0x108)
        s->index = (s->index + 1) % 3;
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.tasks[2 + slot]++;
        s->actor.depth = 50;
        s->actor.mx = s->actor.quads->texture->w >> 1;
        s->actor.my = s->actor.quads->texture->h >> 1;
        s->textures = s->actor.quads->texture;
        gPlayerFlying = 0;
        s->frame = 0;
        s->counter = 0;
        s->delay = 0;
        break;
    case 1:
        gPlayerFlying = 0;
        s->actor.tasks[2 + slot]++;
        HIGH(s->actor.x) = 160;
        HIGH(s->actor.y) = 104;
        HIGH(s->actor.vx) = 0;
        HIGH(s->actor.vy) = 0;
        s->actor.scale = 0;
        s->actor.angle = 0;
        HIGH(s->actor.scaleRate) = 1;
        HIGH(s->actor.turnRate) = 4;
        break;
    case 2:
        addLoaderText(140, 84, gFlightReady);
        if (s->actor.scale >= 4096) {
            s->actor.turnRate = 0;
            s->actor.scaleRate = 0;
            s->actor.scale = 4096;
            s->actor.tasks[2 + slot]++;
            s->timer = 0;
            s->dx = 0;
            s->dy = 0;
        }
        break;
    case 3:
        addLoaderText(144, 84, gFlightStart);
        if (++s->timer > 30) {
            s->actor.tasks[2 + slot]++;
            s->timer = 0;
            s->dx = 0;
            s->dy = 0;
        }
        break;
    case 4:
        gPlayerFlying = 1;
        switch (s->index) {
        case 0:
            rotate = &gLoaderHeld.buttons;
            /* FAKE(asm): keep the pad base live for the two reads. */
            __asm__("" : "=r"(rotate) : "0"(rotate));
            if (*rotate & 0x22)
                s->timer += 96;
            if (*rotate & 0x8001)
                s->timer -= 96;
            s->timer &= 4095;
            s->dy = -rcos(s->timer);
            s->dx = rsin(s->timer);
            s->dx /= 959;
            s->dy /= 959;
            break;
        case 2:
            if ((unsigned)gLoaderFrameCount % 5 == 0 && !(gLoaderHeld.buttons & 0x8023))
                s->dy += 3;
            s->timer = 0x800;
            if (gLoaderHeld.buttons & 0x8001) {
                s->timer = 0xC00;
                if ((unsigned)gLoaderFrameCount % 5 == 0) {
                    s->dx--;
                    s->dy--;
                }
            }
            if (gLoaderHeld.buttons & 0x22) {
                s->timer = 0x400;
                if ((unsigned)gLoaderFrameCount % 5 == 0) {
                    s->dx++;
                    s->dy--;
                }
            }
            if ((gLoaderHeld.buttons & 0x8001) && (gLoaderHeld.buttons & 0x22))
                s->timer = 0;
            if (s->dx < -3)
                s->dx = -3;
            if (s->dy < -3)
                s->dy = -3;
            if (s->dx > 3)
                s->dx = 3;
            if (s->dy > 3)
                s->dy = 3;
            break;
        case 1:
            s->timer = 0x600;
            /* FAKE(asm): prepare the speed before computing the button address. */
            __asm__ volatile("" : : : "$2", "memory");
            speed = 3;
            /* FAKE(asm): keep the pad address after this constant. */
            __asm__ volatile("" : "=r"(speed) : "0"(speed) : "$4", "memory");
            s->dx = speed;
            s->dy = speed;
            steer = &gLoaderHeld.buttons;
            /* FAKE(asm): keep the pad base live through the angle tests. */
            __asm__("" : "=r"(steer) : "0"(steer));
            if (*steer & 0x22) {
                s->timer = 0x200;
                s->dy = -s->dy;
            }
            if (*steer & 0x8001) {
                s->timer = 0xA00;
                s->dx = -s->dx;
            }
            if ((*steer & 0x8001) && (*steer & 0x22))
                s->timer = 0xE00;
            break;
        }
        s->actor.turnRate = 0;
        s->actor.angle &= 4095;
        diff = abs((s16)s->timer - s->actor.angle);
        if (diff >= 128) {
            if (diff < 2048) {
                if (s->actor.angle > s->timer)
                    HIGH(s->actor.turnRate) = -4;
                else
                    HIGH(s->actor.turnRate) = 4;
            } else if (s->actor.angle < s->timer)
                HIGH(s->actor.turnRate) = -4;
            else
                HIGH(s->actor.turnRate) = 4;
        } else {
            s->actor.turnRate = 0;
            s->actor.angle = s->timer;
        }
        if (HIGH(s->actor.vx) > (s16)s->dx)
            s->actor.vx -= 0x10000;
        if (HIGH(s->actor.vx) < (s16)s->dx)
            s->actor.vx += 0x10000;
        if (HIGH(s->actor.vy) > (s16)s->dy)
            s->actor.vy -= 0x10000;
        if (HIGH(s->actor.vy) < (s16)s->dy)
            s->actor.vy += 0x10000;
        if (HIGH(s->actor.x) + HIGH(s->actor.vx) < 8)
            s->actor.tasks[2 + slot]++;
        else if (HIGH(s->actor.x) + HIGH(s->actor.vx) > 288)
            s->actor.tasks[2 + slot]++;
        else if (HIGH(s->actor.y) + HIGH(s->actor.vy) < 0)
            s->actor.tasks[2 + slot]++;
        else if (HIGH(s->actor.y) + HIGH(s->actor.vy) > 160)
            s->actor.tasks[2 + slot]++;
        else if (gTargetActive) {
            dx = abs(gTargetX - (HIGH(s->actor.x) + s->actor.mx));
            dy = abs(gTargetY - (HIGH(s->actor.y) + s->actor.my));
            if (dx + dy < 20)
                s->actor.tasks[2 + slot]++;
        }
        break;
    case 5:
        HIGH(s->actor.turnRate) = 4;
        HIGH(s->actor.scaleRate) = -1;
        s->actor.vx = 0;
        s->actor.vy = 0;
        gPlayerFlying = 0;
        s->actor.tasks[2 + slot]++;
        break;
    case 6:
        if (s->actor.scale <= 0) {
            HIGH(s->actor.turnRate) = 0;
            HIGH(s->actor.scaleRate) = 0;
            s->actor.tasks[2 + slot] = 1;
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
    gPlayerX = HIGH(s->actor.x) + HIGH(s->actor.vx) + s->actor.mx;
    gPlayerY = HIGH(s->actor.y) + HIGH(s->actor.vy) + s->actor.my;
    if (!(gLoaderFrameCount & 3)) {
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
}
