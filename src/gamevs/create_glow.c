#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

typedef struct {
    u8 pad00[0x48];
    int x, y, z;
    u8 pad54[0x28];
    int dx, dy, dz;
} EffectSource;

void spawnObjectGlow(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 4;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        gEffects[i].z = obj->z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
    }
}

void spawnMovingGlow(EffectSource *obj, int dx, int dy, int dz) {
    int i = findFreeEffect();
    if (i >= 0) {
        int z;
        __asm__(""); /* FAKE(asm): preserve the allocation branch delay slot */
        gEffects[i].active = 4;
        gEffects[i].step = 2;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        z = obj->z;
        gEffects[i].dx = dx;
        gEffects[i].dy = dy;
        gEffects[i].dz = dz;
        gEffects[i].z = z;
    }
}

void spawnGlow(int x, int y, int z) {
    int i = findFreeEffect();
    if (i >= 0) {
        __asm__(""); /* FAKE(asm): preserve the allocation branch delay slot */
        gEffects[i].active = 4;
        gEffects[i].x = x;
        gEffects[i].y = y;
        gEffects[i].z = z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
    }
}
