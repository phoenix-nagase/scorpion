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
extern void createObjectTrail(AttackObject *);
extern int gTrailFrame;

void updateTrailObject(AttackObject *obj) {
    /* FAKE(asm): carry the current object across the trail test */
    register AttackObject *current __asm__("$4");
    register int frame __asm__("$2");
    register int period __asm__("$3");
    switch (obj->step) {
    case 0:
        if (obj->health <= 0) {
            obj->step++;
            obj->x = obj->homeX;
            obj->y = obj->homeY;
            obj->z = obj->homeZ;
        } else clearOutsideRange(obj, 0xFF00000);
        break;
    case 1:
        updateDamagedObject(obj);
        frame = gTrailFrame;
        period = 26;
        __asm__("" : "=r"(period) : "0"(period)); /* FAKE(asm): retain the hardware remainder */
        period = frame % period;
        current = obj;
        if (period == 0) {
            createObjectTrail(current);
            current = obj;
        }
        clearOutsideRange(current, 0xFF00000);
        break;
    }
}
