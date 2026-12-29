#include "title_nav.h"

void updateTitleBindingSlots(int player) {
    MenuEntry *entries;
    TitlePart *parts;
    switch (gSharedState->unknown[player + 3]) {
    case 0:
        entries = gMenuObjects[15].parts;
        parts = gMenuObjects[14].parts;
        switch (gSharedState->options[player]) {
        case 0:
            entries[11].flags = 0x80000000;
            entries[12].flags = 0x80000000;
            parts[13].sprite.attr = 0x80000000;
            parts[14].sprite.attr = 0x80000000;
            break;
        case 1:
            entries[11].flags = 0;
            entries[12].flags = 0;
            parts[13].sprite.attr = 0;
            parts[14].sprite.attr = 0;
            break;
        }
        break;
    case 1:
        entries = gMenuObjects[19].parts;
        parts = gMenuObjects[18].parts;
        switch (gSharedState->options[player]) {
        case 0:
            entries[1].flags = 0x80000000;
            entries[4].flags = 0x80000000;
            parts[3].sprite.attr = 0x80000000;
            parts[6].sprite.attr = 0x80000000;
            break;
        case 1:
            entries[1].flags = 0;
            entries[4].flags = 0;
            parts[3].sprite.attr = 0;
            parts[6].sprite.attr = 0;
            break;
        }
        break;
    }
}
