#include "scene.h"

int gSelectionPadLock;
extern void initSelectionCharacters(void), initSelectionLabels(void), initSelectionTimingBars(void), resetSelectionObjects(void);
extern void copyMissionWords(int, int, SelectionOT **);

void setupSelectionMenu(void) {
    SelectionOT *tables[2];
    initSelectionCharacters();
    initSelectionLabels();
    initSelectionTimingBars();
    resetSelectionObjects();
    gSelectionPadLock = 0;
    tables[0] = &gSelectionTableA[0];
    tables[1] = &gSelectionTableB[0];
    copyMissionWords(0, 2, tables);
    tables[0] = &gSelectionTableA[1];
    tables[1] = &gSelectionTableB[1];
    copyMissionWords(1, 2, tables);
}
