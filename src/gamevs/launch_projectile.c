#include "types.h"

typedef struct {
    int type, distance, index, parent;
    u8 pad10[0x14];
    int model, frame, field2C, active;
    u8 pad34[0x14];
    int x, y, z, field54, speed;
    int pitch, yaw, roll;
    u8 pad68[0x24];
    int launchPitch, launchYaw;
    u8 pad94[0x8C];
    int timer, field124;
} Projectile;

extern Projectile gSmallObjects[];
extern int findFreeSmallObject(void);

#define CURRENT (*(Projectile *)((char *)gSmallObjects + offset))

void launchProjectile(Projectile *source) {
    int i = findFreeSmallObject();
    if (i >= 0) {
        register int offset __asm__("$2"); /* FAKE(asm): reuse the comparison register for the slot offset */
        register int parent __asm__("$3"); /* FAKE(asm): retain the object index through offset calculation */
        register int speed __asm__("$2"); /* FAKE(asm): keep the sum in the comparison register */
        register int boost __asm__("$3") = 0x120000; /* FAKE(asm): form the speed increment in two stages */
        __asm__("" : "=r"(boost) : "0"(boost)); /* FAKE(asm): split the load */
        gSmallObjects[i].active = 1;
        gSmallObjects[i].x = source->x;
        gSmallObjects[i].y = source->y;
        gSmallObjects[i].z = source->z;
        gSmallObjects[i].pitch = source->pitch;
        gSmallObjects[i].yaw = source->yaw;
        gSmallObjects[i].roll = source->roll;
        speed = source->speed;
        speed += boost | 0xC000;
        gSmallObjects[i].speed = speed;
        __asm__(""); /* FAKE(asm): keep the speed limit after the update */
        if (gSmallObjects[i].speed > 0x1FFFFF) {
            gSmallObjects[i].speed = 0x1FFFFF;
        }
        offset = ((i << 3) + i) << 2;
        parent = source->index;
        offset = (offset + i) << 3;
        CURRENT.parent = parent;
        CURRENT.model = source->type;
    }
}
