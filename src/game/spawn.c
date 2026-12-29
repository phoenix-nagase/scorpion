#include "types.h"

typedef struct { int x, y, z; } PlacementVector;
typedef struct {
    int type;
    u8 pad04[0x20];
    int model, frame, field2C, active, field34, field38, field3C;
    int field40, health;
    PlacementVector position;
    u8 pad54[8];
    PlacementVector rotation;
    u8 pad68[0xA4];
    int state[5];
    u8 pad120[0x18];
    int field138, field13C, field140;
} SpawnObject;
extern SpawnObject *gFlightObjects[];
extern u8 gObjectKinds[];
extern s16 gObjectHealth[];

void placeSpecialObject(int i, int type, int id, int frame, int extra, int a, int b, PlacementVector *pos, PlacementVector *rot) {
    register int active __asm__("$2"); /* FAKE(asm): preserve activity state across the object lookup */
    gFlightObjects[i]->type = type;
    gFlightObjects[i]->model = id;
    active = gObjectKinds[id];
    gFlightObjects[i]->active = active;
    gFlightObjects[i]->health = gObjectHealth[id];
    gFlightObjects[i]->frame = frame;
    gFlightObjects[i]->field40 = extra;
    gFlightObjects[i]->field138 = gFlightObjects[i]->field140 =
    gFlightObjects[i]->state[0] = gFlightObjects[i]->state[1] = gFlightObjects[i]->state[2] =
        gFlightObjects[i]->state[3] = gFlightObjects[i]->state[4] = 0;
    gFlightObjects[i]->field34 = a;
    gFlightObjects[i]->field3C = b;
    gFlightObjects[i]->position.x = pos->x;
    gFlightObjects[i]->position.y = pos->y;
    gFlightObjects[i]->position.z = pos->z;
    gFlightObjects[i]->rotation.x = rot->x;
    gFlightObjects[i]->rotation.y = rot->y;
    gFlightObjects[i]->rotation.z = rot->z;
}
