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
extern MovingObject *gFlightObjects[];

void updateShadow(MovingObject *obj) {
    switch (obj->step) {
    case 0:
        obj->frame = 3;
        obj->step++;
    case 1:
        if (gFlightObjects[obj->timer]->y < -288) {
            obj->x = gFlightObjects[obj->timer]->x;
            obj->y = (getTerrainHeight(&gFlightObjects[obj->timer]->x) - 58) << 12;
            obj->z = gFlightObjects[obj->timer]->z;
            obj->pitch = obj->roll = 0;
            if ((unsigned)(gFlightObjects[obj->timer]->pitch - 0x5A000) < 0xB4000)
                obj->yaw = gFlightObjects[obj->timer]->yaw + 0xB4000;
            else obj->yaw = gFlightObjects[obj->timer]->yaw;
            if (!gFlightObjects[obj->timer]->frame) obj->active = 0;
        }
        break;
    }
}
