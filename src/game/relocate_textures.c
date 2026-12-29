#include "types.h"

typedef struct { u32 count; u32 offsets[0]; } TexturePack;

void relocateTexturePack(TexturePack *pack) {
    unsigned int i;
    if (pack->offsets[0] < (u32)pack) {
        for (i = 0; i < pack->count; i++) {
            pack->offsets[i] += (u32)pack;
        }
    }
}
