#include "types.h"

extern u8 gFirstView, gSecondView;
extern u8 *gVersusView;

void selectFirstView(void) {
    gVersusView = &gFirstView;
}

void selectSecondView(void) {
    gVersusView = &gSecondView;
}
