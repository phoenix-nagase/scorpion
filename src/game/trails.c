#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

typedef struct {
    u8 pad00[0x48];
    int x, y, z;
    u8 pad54[0x28];
    int dx, dy, dz;
} EffectSource;

typedef struct { int x, y, z; } EffectVector;

void createMovingTrail(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 3;
        gEffects[i].firstFrame = 9;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        gEffects[i].z = obj->z;
        gEffects[i].dx = obj->dx;
        gEffects[i].dy = obj->dy;
        gEffects[i].dz = obj->dz;
        gEffects[i].timer = 0x2000;
    }
}

void createObjectTrail(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 3;
        gEffects[i].firstFrame = 9;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        gEffects[i].z = obj->z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
        gEffects[i].timer = 0x2000;
    }
}

void createLargeTrail(EffectVector *pos) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 3;
        gEffects[i].firstFrame = 9;
        gEffects[i].x = pos->x;
        gEffects[i].y = pos->y;
        gEffects[i].z = pos->z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
        gEffects[i].timer = 0x8000;
    }
}

void createTrail(EffectVector *pos, int scale) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 3;
        gEffects[i].firstFrame = 9;
        gEffects[i].x = pos->x;
        gEffects[i].y = pos->y;
        gEffects[i].z = pos->z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
        gEffects[i].timer = scale;
    }
}

void createAlternateTrail(EffectVector *pos, int scale) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 3;
        gEffects[i].firstFrame = 17;
        gEffects[i].x = pos->x;
        gEffects[i].y = pos->y;
        gEffects[i].z = pos->z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
        gEffects[i].timer = scale;
    }
}
