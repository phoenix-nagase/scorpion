#include "spu_state.h"

int writeSpuState(SoundState *state) {
    unsigned int mask = state->mask;
    int all = mask == 0;
    if (all || (mask & 0x1)) {
        gSpuRegisters[0xC0] = state->mainLeft;
    }
    if (all || (mask & 0x2)) {
        gSpuRegisters[0xC1] = state->mainRight;
    }
    if (all || (mask & 0x4)) {
        gSpuRegisters[0xC2] = state->reverbLeft;
    }
    if (all || (mask & 0x8)) {
        gSpuRegisters[0xC3] = state->reverbRight;
    }
    if (all || (mask & 0x10)) {
        gSpuRegisters[0xD8] = state->cdLeft;
    }
    if (all || (mask & 0x20)) {
        gSpuRegisters[0xD9] = state->cdRight;
    }
    if (all || (mask & 0x100)) {
        if (!state->cdReverb) gSpuRegisters[0xD5] &= ~4;
        else gSpuRegisters[0xD5] |= 4;
    }
    if (all || (mask & 0x400)) {
        if (!state->cdMix) gSpuRegisters[0xD5] &= ~1;
        else gSpuRegisters[0xD5] |= 1;
    }
    if (all || (mask & 0x40)) {
        gSpuRegisters[0xDA] = state->extLeft;
    }
    if (all || (mask & 0x80)) {
        gSpuRegisters[0xDB] = state->extRight;
    }
    if (all || (mask & 0x200)) {
        if (!state->extReverb) gSpuRegisters[0xD5] &= ~8;
        else gSpuRegisters[0xD5] |= 8;
    }
    if (all || (mask & 0x800)) {
        if (!state->extMix) gSpuRegisters[0xD5] &= ~2;
        else gSpuRegisters[0xD5] |= 2;
    }
    if (all || (mask & 0x1000)) {
        gSpuRegisters[0xD5] &= ~0x3F00;
        gSpuRegisters[0xD5] |= (state->noiseClock & 63) << 8;
    }
    if (all || (mask & 0x2000)) {
        gSpuRegisters[0xD5] &= ~0x80;
        gSpuRegisters[0xD5] |= (state->reverbEnabled & 1) << 7;
    }
    if (all || (mask & 0x4000)) {
        gSpuRegisters[0xD6] &= ~0xE;
        gSpuRegisters[0xD6] |= (state->transferMode & 7) << 1;
    }
    if (all || (mask & 0x8000)) {
        gSpuRegisters[0xD6] &= ~0x1;
        gSpuRegisters[0xD6] |= (state->field2A & 1) << 0;
    }
    return 0;
}
