#include "effect.h"

void updateGlow(Effect *e) {
    switch (e->step) {
    case 0:
        e->frame = 2;
        e->r = e->g = e->b = 64;
        e->flags = 0x60000000;
        e->timer = 15;
        e->step++;
        break;
    case 1:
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
        break;
    case 2:
        e->frame = 2;
        e->r = e->g = e->b = 128;
        e->flags = 0x60000000;
        e->timer = 127;
        e->scaleX = e->scaleY = 0x2000;
        e->step++;
        break;
    case 3:
        if (--e->timer >= 0) {
            int brightness;
            e->field68 += 0x2000;
            brightness = e->b + 255;
            e->b = brightness;
            e->g = brightness;
            e->r = brightness;
            if (e->dx || e->dy || e->dz) {
                e->x += e->dx;
                e->y += e->dy;
                e->z += e->dz;
                e->dx += 512;
                e->dy -= 1024;
                e->dz += 512;
                e->scaleX = e->scaleY += 256;
            }
        } else {
            e->active = 0;
        }
    }
}
