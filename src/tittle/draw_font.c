#include "title_sprite.h"
#include "scene.h"

extern int gTitleBuffer;
extern SelectionOT gTitleOT[];
typedef struct { u16 count; TitleSprite glyphs[1024]; } CharacterList;
extern CharacterList gTitleCharacters;
extern void func_8003A16C(TitleSprite *, SelectionOT *, int);

void drawTitleFont(void) {
    TitleSprite *sprite;
    unsigned i;
    for (i = 0, sprite = gTitleCharacters.glyphs; i < gTitleCharacters.count; i++, sprite++) {
        func_8003A16C(sprite, &gTitleOT[gTitleBuffer], 0);
    }
    gTitleCharacters.count = 0;
}
