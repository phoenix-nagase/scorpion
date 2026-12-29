#include "effect.h"

void updateFlash(Effect *e) {
    switch (e->step) {
    case 0:
        e->frame = 1;
        e->r = e->g = e->b = 48;
        e->flags = 0x50000000;
        e->timer = 12;
        e->field94 = 1;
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
        e->frame = 5;
        e->r = e->g = e->b = 128;
        e->scaleX = e->scaleY = 0x4000;
        e->flags = 0;
        e->step++;
        break;
    case 3:
        if (--e->timer && ++e->frame >= 9) {
            e->active = 0;
        }
    }
}
