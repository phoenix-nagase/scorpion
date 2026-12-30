#include "types.h"

extern void animateSelectionChange(int);
extern int gChangingPlayer;
extern int gPreviousChoices[], gVersusSelections[];

void updateSelectionChange(void) {
    int i;

    if (gChangingPlayer == 0) {
        for (i = 0; i < 2; i++) {
            if (gPreviousChoices[i] != gVersusSelections[i]) {
                gChangingPlayer = i + 1;
                break;
            }
        }
    }
    if (gChangingPlayer != 0) animateSelectionChange(gChangingPlayer - 1);
}
