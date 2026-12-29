#include "versus.h"

void setVersusSpriteIndex(VersusSprite *sprite) {
    sprite->spriteIndex = (gVersusSelections[sprite->packedId >> 4] & 15) + 17;
}
