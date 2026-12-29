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

extern void initLinkedEffect(AttackObject *);
extern void moveLinkedEffect(AttackObject *);
extern void checkEffectLink(AttackObject *);

void updateLinkedEffect(AttackObject *obj) {
    switch (obj->state) {
    case 0: initLinkedEffect(obj); break;
    case 1: moveLinkedEffect(obj); break;
    case 2: checkEffectLink(obj); break;
    }
}
