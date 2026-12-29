#include "effect.h"

void updateDriftingEffect(Effect *e) {
    switch (e->step) {
    case 0:
        e->frame = e->firstFrame;
        e->step++;
        e->r = e->g = e->b = 128;
        e->flags = 0;
        e->scaleX = e->scaleY = e->timer;
        e->timer = 1;
        break;
    case 1:
        ++e->timer;
        if (e->timer != (e->timer / 2) * 2 && ++e->frame > e->firstFrame + 7) {
            e->active = 0;
        }
        e->x += e->dx;
        e->y += e->dy;
        e->z += e->dz;
    }
}
