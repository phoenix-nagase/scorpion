#ifndef GAME_AIRCRAFT_H
#define GAME_AIRCRAFT_H

#include "types.h"

typedef struct {
    u8 pad00[0x24];
    int model;
    u8 pad28[0x30];
    int speed;
    u8 pad5C[0xB0];
    int state;
    u8 pad110[0x1C];
    int burst;
    u8 pad130[0x18];
    int acceleration;
} Aircraft;

#endif
