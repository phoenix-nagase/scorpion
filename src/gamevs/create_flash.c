#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

typedef struct { int x, y, z; } EffectVector;

void spawnFlash(EffectVector *pos) {
    int i = findFreeEffect();
    if (i >= 0) {
        __asm__(""); /* FAKE(asm): preserve the allocation branch delay slot */
        gEffects[i].active = 2;
        gEffects[i].x = pos->x;
        gEffects[i].y = pos->y;
        gEffects[i].z = pos->z;
    }
}
