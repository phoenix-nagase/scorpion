#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

typedef struct {
    u8 pad00[0x48];
    int x, y, z;
    u8 pad54[0x28];
    int dx, dy, dz;
} EffectSource;

void spawnMovingTrail(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        __asm__(""); /* FAKE(asm): preserve the allocation branch delay slot */
        gEffects[i].active = 3;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        gEffects[i].z = obj->z;
        gEffects[i].dx = obj->dx;
        gEffects[i].dy = obj->dy;
        gEffects[i].dz = obj->dz;
    }
}

void spawnObjectTrail(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 3;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        gEffects[i].z = obj->z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
    }
}
