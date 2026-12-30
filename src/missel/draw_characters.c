#include "../tittle/title_sprite.h"
#include "scene.h"

extern int gSelectionFrame, gSelectionPaused;
extern TitleSprite gSelectionCharacters[];
typedef struct { u16 count; TitleSprite glyphs[1024]; } CharacterList;
extern CharacterList gTitleCharacters;
extern void GsSortSprite(TitleSprite *, SelectionOT *, int);

void drawSelectionCharacters(void) {
    unsigned i;
    TitleSprite *p = gSelectionCharacters;
    for (i = 0; i < gTitleCharacters.count; i++, p++) {
        GsSortSprite(p, &gSelectionSmallTable[gSelectionFrame], 0);
    }
    if (!gSelectionPaused) gTitleCharacters.count = 0;
}
