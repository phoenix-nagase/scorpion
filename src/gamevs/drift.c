#include "effect.h"

void updateDriftingEffect(Effect *e) {
    switch (e->step) {
    case 0:
        e->frame = 9;
        e->flags = 0;
        e->step++;
        e->r = e->g = e->b = 128;
        e->scaleX = e->scaleY = 0x2000;
        e->timer = 1;
        break;
    case 1:
        ++e->timer;
        if (e->timer != (e->timer / 2) * 2 && ++e->frame >= 17) {
            e->active = 0;
        }
        e->scaleX += 256;
        e->x += e->dx;
        e->y += e->dy;
        e->z += e->dz;
    }
}
