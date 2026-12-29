#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

typedef struct {
    u8 pad00[0x48];
    int x, y, z;
    u8 pad54[0x28];
    int dx, dy, dz;
} EffectSource;

void createObjectGlow(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        int z, scale;
        gEffects[i].active = 4;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        z = obj->z;
        scale = 0x2000;
        __asm__("" : "=r"(scale) : "0"(scale)); /* FAKE(asm): keep scale live across the velocity reset */
        gEffects[i].z = z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
        gEffects[i].scaleX = gEffects[i].scaleY = scale;
    }
}

void createMovingObjectGlow(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 4;
        gEffects[i].step = 2;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        gEffects[i].z = obj->z;
        gEffects[i].dx = -0x1000;
        gEffects[i].dy = -0x1000;
        gEffects[i].dz = -0x1000;
        gEffects[i].timer = 127;
        gEffects[i].scaleX = gEffects[i].scaleY = 0x2000;
    }
}

void createMovingGlow(int x, int y, int z) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 4;
        gEffects[i].step = 2;
        gEffects[i].x = x;
        gEffects[i].y = y;
        gEffects[i].z = z;
        gEffects[i].dx = -0x1000;
        gEffects[i].dy = -0x1000;
        gEffects[i].dz = -0x1000;
        gEffects[i].timer = 127;
        gEffects[i].scaleX = gEffects[i].scaleY = 0x2000;
    }
}

void createTimedGlow(int x, int y, int z, int timer) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 4;
        gEffects[i].step = 2;
        gEffects[i].x = x;
        gEffects[i].y = y;
        gEffects[i].z = z;
        gEffects[i].dx = -0x1000;
        gEffects[i].dy = -0x1000;
        gEffects[i].dz = -0x1000;
        gEffects[i].timer = timer;
        gEffects[i].scaleX = gEffects[i].scaleY = 0x2000;
    }
}

void createGlow(int x, int y, int z) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 4;
        gEffects[i].x = x;
        gEffects[i].y = y;
        gEffects[i].z = z;
        gEffects[i].dx = gEffects[i].dy = gEffects[i].dz = 0;
        gEffects[i].scaleX = gEffects[i].scaleY = 0x2000;
    }
}

void createVerticalObjectGlow(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        int z;
        gEffects[i].active = 4;
        gEffects[i].step = 4;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        z = obj->z;
        gEffects[i].dx = 0;
        gEffects[i].dz = 0;
        gEffects[i].z = z;
        gEffects[i].dy = -0x1400;
        gEffects[i].timer = 127;
        gEffects[i].scaleX = gEffects[i].scaleY = 0x2000;
    }
}

void createVerticalGlow(int x, int y, int z) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 4;
        gEffects[i].step = 4;
        gEffects[i].x = x;
        gEffects[i].y = y;
        gEffects[i].z = z;
        gEffects[i].dx = 0;
        gEffects[i].dy = -0x1FB8;
        gEffects[i].dz = 0;
        gEffects[i].timer = 95;
        gEffects[i].scaleX = gEffects[i].scaleY = 0x4000;
    }
}
