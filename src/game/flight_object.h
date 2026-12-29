#ifndef GAME_FLIGHT_OBJECT_H
#define GAME_FLIGHT_OBJECT_H

#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active;
    int field34;
    u8 pad38[0xC];
    int health;
    u8 pad48[0xC4];
    int state;
    u8 pad110[0x40];
    int flags;
    u8 pad154[0x48];
} FlightObject;

typedef struct {
    u8 pad00[0x28];
    int field28, field2C, active;
    u8 pad34[0xD8];
    u8 field10C;
    u8 pad10D[0x1B];
} SmallObject;

extern FlightObject gObjects[];
extern FlightObject *gFlightObjects[];
extern SmallObject gSmallObjects[];

#endif
