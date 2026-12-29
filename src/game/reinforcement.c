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

typedef struct { int model, type; } SpawnPair;
typedef struct { SpawnPair pairs[2]; } SpawnPairs;
extern SpawnPairs gReinforcementTypes;
extern int gReinforcementIndex;
extern int gTrailFrame;
extern void initMissionObject(SpecialObject *, int, int, int, int, int, int, int);

void updateReinforcement(SpecialObject *source) {
    SpawnPairs defs = gReinforcementTypes;
    /* FAKE(asm): preserve the original offset and argument registers */
    register int i __asm__("$4");
    register int offset __asm__("$3");
    register int frame __asm__("$2");
    register SpecialObject *obj __asm__("$4");
    register SpawnPair *pair __asm__("$5");
    register SpawnPair *other __asm__("$3");
    if (gReinforcementIndex < 0) {
        i = findFreeObject();
        if (i >= 0) {
            offset = i << 1;
            gReinforcementIndex = i;
            offset = offset + i;
            offset = (offset << 2) + i;
            offset = (offset << 3) - i;
            frame = gTrailFrame;
            offset <<= 2;
            obj = gObjects;
            __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
            pair = &defs.pairs[frame & 1];
            frame = source->x;
            __asm__("" : "=r"(frame) : "0"(frame)); /* FAKE(asm): preserve load and argument order */
            obj = (SpecialObject *)(long)(offset + (long)obj);
            other = pair;
            initMissionObject(obj, pair->model, 2, other->type, frame / 4096,
                          source->y / 4096 - 256, source->z / 4096, source->yaw);
        }
    } else if (gObjects[gReinforcementIndex].health <= 0) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        gReinforcementIndex = -1;
    }
}
