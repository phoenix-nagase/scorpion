#include "menu.h"

extern int gTitleChoiceData[][3];
extern int gTitleOptionPlayer;

void cycleControllerBinding(int key, int row, int *unused, int layout) {
    int i, j;
    int old;
    for (i = 0; i < 14; i++) {
        if (gSharedState->bindings[gTitleOptionPlayer][layout][i] == key) break;
    }
    for (j = 0; gTitleChoiceData[row][j] >= 0; j++) {
        if (gTitleChoiceData[row][j] == i) break;
    }
    if (gTitleChoiceData[row][j] < 0) return;
    j++;
    if (gTitleChoiceData[row][j] < 0) j = 0;
    if (gTitleChoiceData[row][j] < 0) return;
    old = gSharedState->bindings[gTitleOptionPlayer][layout][gTitleChoiceData[row][j]];
    gSharedState->bindings[gTitleOptionPlayer][layout][gTitleChoiceData[row][j]] = key;
    gSharedState->bindings[gTitleOptionPlayer][layout][i] = old;
}
