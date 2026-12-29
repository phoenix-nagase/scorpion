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


int checkObjectHealth(AttackObject *obj) {
    if (obj->health <= 0) {
        obj->state = 1;
        obj->phase = 0;
        return 1;
    }
    return 0;
}
