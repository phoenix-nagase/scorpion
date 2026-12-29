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

extern int checkAttackTarget(AttackObject *, int);
extern void dropSpecialObject(AttackObject *);
extern int gDropEnabled;
extern int gDifficulty;
extern int gDropPeriods[];

void updateBombAttack(AttackObject *obj) {
    obj->timer--;
    if (checkAttackTarget(obj, obj->target) && obj->distance < 0x3200 &&
        obj->timer % gDropPeriods[gDifficulty] == 0 && gDropEnabled > 0) {
        dropSpecialObject(obj);
    }
    if (obj->health <= 0) obj->state = 0;
}
