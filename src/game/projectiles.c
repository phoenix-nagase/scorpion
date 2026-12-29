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

typedef struct { int x, y, z; } LaunchVector;

void launchAt(Projectile *source, LaunchVector *pos, LaunchVector *rot) {
    int i = findFreeSmallObject();
    if (i >= 0) {
        gSmallObjects[i].active = 1;
        gSmallObjects[i].x = pos->x;
        gSmallObjects[i].y = pos->y;
        gSmallObjects[i].z = pos->z;
        gSmallObjects[i].pitch = rot->x;
        gSmallObjects[i].yaw = rot->y;
        gSmallObjects[i].speed = 0x100000;
        gSmallObjects[i].parent = source->index;
        gSmallObjects[i].model = source->type;
        gSmallObjects[i].timer = 15;
    }
}

void launchAlternate(Projectile *source) {
    int i = findFreeSmallObject();
    if (i >= 0) {
        gSmallObjects[i].active = 1;
        gSmallObjects[i].x = source->x;
        gSmallObjects[i].y = source->y;
        gSmallObjects[i].z = source->z;
        gSmallObjects[i].pitch = source->launchPitch;
        gSmallObjects[i].yaw = source->launchYaw;
        gSmallObjects[i].speed = 0x100000;
        gSmallObjects[i].parent = source->index;
        gSmallObjects[i].model = source->type;
        gSmallObjects[i].timer = 40;
    }
}
