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
extern int checkProjectileHit(MovingObject *);
extern void createObjectFlash(MovingObject *);

void updateProjectile(MovingObject *obj) {
    switch (obj->step) {
    case 0:
        obj->frame = 1;
        obj->dz = obj->speed;
        obj->startX = obj->x;
        obj->startY = obj->y;
        obj->startZ = obj->z;
        obj->step++;
        obj->launchPitch = obj->pitch;
        obj->launchYaw = obj->yaw;
        __asm__(""); /* FAKE(asm): finish the orientation stores before clearing velocity */
        {
            int roll = obj->roll;
            obj->dx = obj->dy = obj->fieldFC = 0;
            __asm__(""); /* FAKE(asm): delay the velocity argument until the stores finish */
            obj->launchRoll = roll;
        }
        computeVelocity(&obj->x);
        break;
    case 1:
        obj->x += obj->dx;
        obj->y += obj->dy;
        obj->z += obj->dz;
        if (obj->timer-- >= 0) {
            if (obj->y < (getTerrainHeight(&obj->x) << 12) && checkProjectileHit(obj) < 0) break;
            createObjectFlash(obj);
        }
        obj->active = 0;
        break;
    }
}
