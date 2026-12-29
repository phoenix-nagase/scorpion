#include "menu.h"

extern MenuEntry *gMenuEntries;

int updateMenuOptionPair(MenuItem *item) {
    MenuEntry *entries = gMenuEntries;
    switch (gSharedState->options[item->option]) {
    case 0:
        entries[1].flags = 0x80000000;
        entries[4].flags = 0x80000000;
        break;
    case 1:
        entries[1].flags = 0;
        entries[4].flags = 0;
        break;
    }
    return 2;
}
