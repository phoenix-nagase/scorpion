#ifndef VERSUS_FLIGHT_OBJECT_H
#define VERSUS_FLIGHT_OBJECT_H

#include "types.h"

typedef struct { int x, y, z; } PlacementVector;
typedef struct {
    int type, order;
    int index, parent, child, field14, target, field1C, count;
    int model, frame, field2C, active, field34, field38, field3C;
    int field40, health;
    PlacementVector position;
    u8 pad54[8];
    PlacementVector rotation;
} VersusFlightObject;
extern VersusFlightObject *gFlightObjects[];

#endif
