#include "types.h"

typedef struct { u32 count; u32 offsets[0]; } TexturePack;
extern void relocateTexturePack(TexturePack *);
extern void loadTexture(u32 *);

void loadTexturePack(TexturePack *pack) {
    unsigned int i;
    relocateTexturePack(pack);
    for (i = 0; i < pack->count; i++) {
        __asm__(""); /* FAKE(asm): keep the loop branch delay slot empty */
        loadTexture((u32 *)pack->offsets[i]);
    }
}
