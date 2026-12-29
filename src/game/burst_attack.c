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
extern void launchAlternate(AttackObject *);
extern int gDropEnabled;

void updateBurstAttack(AttackObject *obj) {
    obj->timer = (obj->timer - 1) & 63;
    if (checkAttackTarget(obj, obj->target) && obj->distance < 0x3000 &&
        obj->timer < 6 && gDropEnabled > 0) {
        launchAlternate(obj);
    }
    if (obj->health <= 0) obj->state = 0;
}
