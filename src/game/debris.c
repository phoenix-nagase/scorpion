#include "effect.h"

extern int biosRand(void);
void updateFlyingDebris(Effect *);
void updateRisingDebris(Effect *);
void updateStillDebris(Effect *);

void updateDebris(Effect *e) {
    switch (e->step) {
    case 0: updateFlyingDebris(e); break;
    case 1: updateRisingDebris(e); break;
    case 2: updateStillDebris(e); break;
    }
}

void updateFlyingDebris(Effect *e) {
    /* FAKE(asm): keep signed random reductions in v1 and v0 */
    register int tmp __asm__("$3");
    register int value __asm__("$2");

    switch (e->firstFrame) {
    case 0:
        tmp = biosRand();
        if (tmp < 0) tmp += 8191;
        value = tmp >> 13;
        tmp = value;
        if (value < 0) value += 3;
        value = tmp - ((value >> 2) << 2);
        e->frame = value + 25;
        e->r = e->g = e->b = 128;
        e->field94 = 1;
        e->timer = 49;
        e->flags = 0;
        e->firstFrame++;
        break;
    case 1:
        if (--e->timer >= 0) {
            e->field68 += 0xA000;
            e->dy += 0x1000;
            e->x += e->dx;
            e->y += e->dy;
            e->z += e->dz;
        } else {
            e->active = 0;
        }
        break;
    }
}

void updateRisingDebris(Effect *e) {
    /* FAKE(asm): keep signed random reductions in v1 and v0 */
    register int tmp __asm__("$3");
    register int value __asm__("$2");

    switch (e->firstFrame) {
    case 0:
        tmp = biosRand();
        if (tmp < 0) tmp += 8191;
        value = tmp >> 13;
        tmp = value;
        if (value < 0) value += 3;
        value = tmp - ((value >> 2) << 2);
        e->frame = value + 25;
        e->r = e->g = e->b = 128;
        e->flags = 0;
        biosRand();
        e->scaleX = e->scaleY = 0x2800;
        value = biosRand() / 2;
        tmp = value;
        if (value < 0) value += 3;
        value = tmp - ((value >> 2) << 2);
        e->dy = (value << 12) + 0x1000;
        e->field94 = 1;
        e->timer = 49;
        e->firstFrame++;
        break;
    case 1:
        if (--e->timer >= 0) {
            e->field68 += 0xA000;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            tmp = e->dy;
            value = e->y;
            tmp += 0x1000;
            e->dy = tmp;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            e->y = value + tmp;
        } else {
            e->active = 0;
        }
        break;
    }
}

void updateStillDebris(Effect *e) {
    /* FAKE(asm): keep signed random reductions in v1 and v0 */
    register int tmp __asm__("$3");
    register int value __asm__("$2");

    switch (e->firstFrame) {
    case 0:
        tmp = biosRand();
        if (tmp < 0) tmp += 8191;
        value = tmp >> 13;
        tmp = value;
        if (value < 0) value += 3;
        value = tmp - ((value >> 2) << 2);
        e->frame = value + 25;
        e->r = e->g = e->b = 128;
        e->scaleX = e->scaleY = e->timer;
        e->field94 = 1;
        e->timer = 49;
        e->flags = 0;
        e->firstFrame++;
        break;
    case 1:
        if (--e->timer >= 0) {
            e->field68 += 0xA000;
        } else {
            e->active = 0;
        }
        break;
    }
}
