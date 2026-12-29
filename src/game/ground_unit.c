#include "types.h"

typedef struct {
    u8 pad00[0x24];
    int model;
    u8 pad28[0xE4];
    int state, field110, phase, step;
} GroundUnit;
extern u8 gGroundBehaviors[][2];
extern void updateDamagedObject(GroundUnit *);
extern void updateTurret(GroundUnit *);
extern void updateTimedAttack(GroundUnit *);
extern int checkObjectHealth(GroundUnit *);
extern void updateFallingObject(GroundUnit *);
extern void updateTrailObject(GroundUnit *);
extern void updateRotatingObject(GroundUnit *);
extern void clearOutsideRange(GroundUnit *, int);

void updateGroundUnit(GroundUnit *obj) {
    static void *const states[] = {
        &&init, &&damaged, &&turret, &&timed, &&health, &&fall, &&trail, &&rotate, &&clear
    };
    /* FAKE(asm): preserve the state and argument registers */
    register int state __asm__("$3") = obj->state;
    register int index __asm__("$2") = 8;
    __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)state > (unsigned)index) return;
    index = state << 2;
    goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
init:
    index = gGroundBehaviors[obj->model - 32][0];
    obj->step = 0;
    obj->phase = 0;
    obj->state = index;
    return;
damaged:
    updateDamagedObject(obj);
    return;
turret:
    updateTurret(obj);
    return;
timed:
    updateTimedAttack(obj);
    return;
health:
    if (!checkObjectHealth(obj)) clearOutsideRange(obj, 0xFF00000);
    return;
fall:
    updateFallingObject(obj);
    return;
trail:
    updateTrailObject(obj);
    return;
rotate:
    updateRotatingObject(obj);
    return;
clear:
    clearOutsideRange(obj, 0xFF00000);
}
