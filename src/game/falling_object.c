#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    u8 pad1C[0x28];
    int health, x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0x34];
    int homeX, homeY, homeZ;
    u8 padA8[0x64];
    int state, field110, phase, step;
    u8 pad11C[0x1C];
    int timer;
} AttackObject;

extern void clearOutsideRange(AttackObject *, int);
extern void updateDamagedObject(AttackObject *);

void updateFallingObject(AttackObject *obj) {
    /* FAKE(asm): preserve timer and shift-add register reuse */
    register int timer __asm__("$4");
    register int delta __asm__("$3");
    register int amount __asm__("$2");
    switch (obj->step) {
    case 0:
        if (obj->health <= 0) obj->step++;
        else clearOutsideRange(obj, 0xFF00000);
        break;
    case 1:
        updateDamagedObject(obj);
        timer = obj->timer;
        if (timer > 10) {
            if (timer < 40) {
                delta = 40 - timer;
                amount = (delta << 2) + delta;
                delta = amount << 2;
                amount = (amount + delta) << 2;
                obj->pitch = amount + obj->pitch;
            }
            else obj->step++;
        }
        break;
    case 2:
        updateDamagedObject(obj);
        clearOutsideRange(obj, 0xFF00000);
        break;
    }
}
