#include "types.h"

typedef struct {
    int type, distance, index, parent;
    u8 pad10[0x14];
    int model, frame, field2C, active;
    u8 pad34[0x14];
    int x, y, z, field54, speed;
    int pitch, yaw, roll;
    u8 pad68[0x14];
    int dx, dy, dz, field88;
    int launchPitch, launchYaw, launchRoll;
    u8 pad98[0x64];
    int fieldFC, field100, field104, field108;
    u8 step, pad10D[3];
    int startX, startY, startZ, field11C;
    int timer;
} MovingObject;
extern int getTerrainHeight(int *);
extern void computeVelocity(int *);
extern int checkVsProjectileHit(MovingObject *);
extern void spawnObjectFlash(MovingObject *);

void updateFlightAngles(int *, int *);

void updateVsProjectile(MovingObject *obj) {
    switch (obj->step) {
    case 0:
        obj->frame = 1;
        obj->dz = obj->speed;
        obj->startX = obj->x;
        obj->startY = obj->y;
        obj->startZ = obj->z;
        obj->dx = obj->dy = 0;
        obj->step++;
        obj->timer = 15;
        break;
    case 1:
        ((int *)obj->pad68)[3] = 0;
        ((int *)obj->pad68)[2] = 0;
        ((int *)obj->pad68)[1] = 0;
        __asm__ volatile("" : : "r"(&obj->pitch) : "$5", "memory"); /* FAKE(asm): reload object fields */
        ((int *)obj->pad68)[3] = 4096;
        __asm__ volatile("" : : "r"(&obj->pitch) : "$5", "memory"); /* FAKE(asm): reload object fields */
        updateFlightAngles(&obj->pitch, (int *)obj->pad68 + 1);
        obj->launchPitch = obj->pitch;
        obj->launchYaw = obj->yaw;
        obj->launchRoll = obj->roll;
        computeVelocity((int *)((char *)obj + 0x48));
        __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
        obj->x += obj->dx;
        obj->y += obj->dy;
        obj->z += obj->dz;
        if (obj->timer-- >= 0) {
            if (obj->y < (getTerrainHeight((int *)obj + 18) << 12) && checkVsProjectileHit(obj) < 0) break;
            spawnObjectFlash(obj);
        }
        obj->active = 0;
        break;
    }
}
