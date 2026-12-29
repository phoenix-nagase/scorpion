#ifndef VERSUS_FLIGHT_OBJECT_H
#define VERSUS_FLIGHT_OBJECT_H

#include "types.h"

typedef struct {
    int type, order;
    u8 pad08[0x28];
    int active;
} VersusFlightObject;

extern VersusFlightObject *gFlightObjects[];

#endif
