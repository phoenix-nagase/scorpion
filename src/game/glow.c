#include "effect.h"

void updateGlow(Effect *e) {
    static void *const states[] = { &&start, &&fade, &&init, &&move, &&init, &&rise };
    /* FAKE(asm): preserve the original register allocation */
    register int state __asm__("$3") = e->step;
    register int index __asm__("$2") = 5;
    __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)state > (unsigned)index) return;
    index = state << 2;
    goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
start:
    e->frame = 2;
    e->r = e->g = e->b = 64;
    e->flags = 0x60000000;
    e->field94 = 1;
    e->timer = 15;
    e->step++;
    return;
fade:
    if (--e->timer >= 0) {
        e->field68 += 0x2000;
        {
            /* Subtract four with byte wraparound. */
            int brightness = e->b + 252;
            e->b = brightness;
            e->g = brightness;
            e->r = brightness;
        }
    } else {
        e->active = 0;
    }
    return;
move:
    if (--e->timer >= 0) {
        e->field68 += 0x2000;
        e->r = e->g = e->b = e->timer;
        if (e->dx || e->dy || e->dz) {
            e->x += e->dx;
            e->y += e->dy;
            e->z += e->dz;
            e->dx -= 512;
            e->dy -= 1024;
            e->dz -= 512;
            e->scaleX = e->scaleY += 256;
        }
    } else {
        e->active = 0;
    }
    return;
init:
    e->frame = 2;
    e->r = e->g = e->b = e->timer;
    e->flags = 0x60000000;
    e->field94 = 1;
    e->scaleX = e->scaleY = 0x2000;
    e->step++;
    return;
rise:
    if (--e->timer >= 0) {
        e->field68 += 0x2000;
        e->r = e->g = e->b = e->timer;
        if (e->dx || e->dy || e->dz) {
            e->x += e->dx;
            e->y += e->dy;
            e->z += e->dz;
            e->dy -= 1024;
            e->scaleX = e->scaleY += 256;
        }
    } else {
        e->active = 0;
    }
}
