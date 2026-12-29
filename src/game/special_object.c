#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active, field34;
    int field38, field3C, field40, health;
    int x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0xA4];
    int state, field110, field114, timer;
    u8 pad11C[0x24];
    int field140;
    u8 pad144[0x58];
} SpecialObject;
extern SpecialObject gObjects[];
extern int findFreeObject(void);

void createSpecialObject(int x, int y, int z) {
    volatile int pad[2]; /* FAKE(pad): preserve the original stack frame */
    int i = findFreeObject();
    if (i >= 0) {
        register int parent __asm__("$3"); /* FAKE(asm): keep the source index live through the stores */
        gObjects[i].active = 19;
        gObjects[i].yaw = 0x5A000;
        gObjects[i].speed = 0x11C000;
        parent = gObjects[i].index;
        gObjects[i].field34 = 1;
        gObjects[i].pitch = 0;
        gObjects[i].roll = 0;
        gObjects[i].x = x;
        gObjects[i].y = y;
        gObjects[i].z = z;
        gObjects[i].field40 = 1;
        gObjects[i].field140 = 1;
        gObjects[i].target = 0;
        gObjects[i].parent = parent;
        gObjects[i].type = 2;
        gObjects[i].model = 31;
        gObjects[i].state = 4;
    }
}
