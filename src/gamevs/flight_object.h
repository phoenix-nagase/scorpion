#ifndef VERSUS_FLIGHT_OBJECT_H
#define VERSUS_FLIGHT_OBJECT_H

#include "types.h"

typedef struct { int x, y, z; } PlacementVector;
typedef struct {
    int type, order;
    u8 pad08[0x1C];
    int model, frame, field2C, active, field34, field38, field3C;
    u8 pad40[8];
    PlacementVector position;
    u8 pad54[8];
    PlacementVector rotation;
} VersusFlightObject;
extern VersusFlightObject *gFlightObjects[];

#endif
