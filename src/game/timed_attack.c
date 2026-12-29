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
extern void dropTimedObject(AttackObject *);
extern int checkObjectHealth(AttackObject *);

void updateTimedAttack(AttackObject *obj) {
    switch (obj->phase) {
    case 0:
        obj->timer = 64;
        obj->phase++;
        break;
    case 1:
        if (obj->distance < 0x3200 && !(++obj->timer & 127)) dropTimedObject(obj);
        break;
    }
    if (!checkObjectHealth(obj)) clearOutsideRange(obj, 0xFF00000);
}
