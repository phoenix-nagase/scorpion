#include "menu.h"

extern MenuEntry *gMenuEntriesAlt;

int updateMenuOptionPairAlt(MenuItem *item) {
    MenuEntry *entries = gMenuEntriesAlt;
    switch (gSharedState->options[item->option]) {
    case 0:
        entries[11].flags = 0x80000000;
        entries[12].flags = 0x80000000;
        break;
    case 1:
        entries[11].flags = 0;
        entries[12].flags = 0;
        break;
    }
    return 2;
}
