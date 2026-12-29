#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

typedef struct {
    u8 pad00[0x48];
    int x, y, z;
    u8 pad54[0x28];
    int dx, dy, dz;
} EffectSource;

void createObjectFlash(EffectSource *obj) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 2;
        gEffects[i].step = 2;
        gEffects[i].x = obj->x;
        gEffects[i].y = obj->y;
        gEffects[i].z = obj->z;
    }
}
