#include "types.h"

typedef struct {
    u8 pad00[0x154];
    s32 pitchRate;
    u8 pad158[0xC];
    s32 rollRate;
    u8 pad168[0x14];
    s32 pitchDamping;
    u8 pad180[0x14];
    s32 rollDamping;
} FlightState;

void dampPitchRate(FlightState *state) {
    if (state->pitchRate > 0) {
        state->pitchRate -= state->pitchDamping;
        if (state->pitchRate < 0) {
            state->pitchRate = 0;
        }
    } else {
        state->pitchRate += state->pitchDamping;
        if (state->pitchRate > 0) {
            state->pitchRate = 0;
        }
    }
}

void dampRollRate(FlightState *state) {
    if (state->rollRate > 0) {
        state->rollRate -= state->rollDamping;
        if (state->rollRate < 0) {
            state->rollRate = 0;
        }
    } else {
        state->rollRate += state->rollDamping;
        if (state->rollRate > 0) {
            state->rollRate = 0;
        }
    }
}
