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

extern int gDropEnabled;
extern int gDropMatrix[];
extern void SetTransMatrix(int *);

void dropSpecialObject(SpecialObject *source) {
    volatile int pad[2]; /* FAKE(pad): preserve the original stack frame */
    if (gDropEnabled > 0) {
        int i = findFreeObject();
        if (i >= 0) {
            SetTransMatrix(gDropMatrix);
            gObjects[i].active = 24;
            __asm__(""); /* FAKE(asm): hold the next constant until the slot activates */
            gObjects[i].field34 = 1;
            gObjects[i].x = source->x;
            gObjects[i].y = source->y - 0x40000;
            gObjects[i].z = source->z;
            gObjects[i].yaw = gObjects[i].roll = 0;
            gObjects[i].pitch = 0x59E98;
            gObjects[i].speed = 0x8000;
            gObjects[i].parent = source->index;
            gObjects[i].field40 = 1;
            gObjects[i].target = 0;
            gObjects[i].field140 = 1;
            gObjects[i].type = 2;
            gObjects[i].model = 31;
            gObjects[i].timer = 32;
        }
    }
}
