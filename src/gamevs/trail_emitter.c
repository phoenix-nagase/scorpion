#include "effect.h"

extern Effect gEffects[];
extern int findFreeEffect(void);

#define EMITTED (*(Effect *)((char *)gEffects + offset))
void updateTrailEmitter(Effect *obj) {
    if (--obj->timer >= 0) {
        /* FAKE(asm): reuse the timer registers for each effect coordinate */
        register int period __asm__("$3");
        register int product __asm__("$2");
        int i;
        __asm__("" : : : "memory"); /* FAKE(asm): reload the updated timer */
        product = obj->timer;
        __asm__("" : "=r"(product) : "0"(product)); /* FAKE(asm): preserve the load before the arithmetic */
        period = 7;
        __asm__("" : "=r"(period) : "0"(period)); /* FAKE(asm): retain hardware remainder */
        period = product % period;
        obj->frame = 0;
        if (!period) {
            i = findFreeEffect();
            if (i >= 0) {
                /* FAKE(asm): retain the indexed effect offset across multiplies */
                register int offset __asm__("$4") = ((i << 2) + i) << 3;
                product = obj->step;
                __asm__("" : "=r"(product) : "0"(product)); /* FAKE(asm): preserve the load before the arithmetic */
                offset = (offset + i) << 2;
                obj->step = product + 2;
                EMITTED.active = 2;
                product = obj->step;
                period = obj->dx;
                product *= period;
                __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
                EMITTED.x = product + obj->x;
                product = obj->step;
                period = obj->dy;
                product *= period;
                __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
                EMITTED.y = product + obj->y;
                product = obj->step;
                period = obj->dz;
                product *= period;
                __asm__("nop"); /* FAKE(asm): retain the padding after mflo */
                EMITTED.z = product + obj->z;
                EMITTED.timer = 16;
            }
        }
    } else obj->active = 0;
}
