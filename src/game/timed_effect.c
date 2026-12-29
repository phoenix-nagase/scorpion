#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

void createTimedEffect(int x, int y, int z, int timer) {
    int i = findFreeEffect();
    if (i >= 0) {
        gEffects[i].active = 5;
        gEffects[i].step = 2;
        gEffects[i].firstFrame = 0;
        gEffects[i].x = x;
        gEffects[i].y = y;
        gEffects[i].z = z;
        gEffects[i].timer = timer;
    }
}
