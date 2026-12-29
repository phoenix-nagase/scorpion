#include "title_nav.h"

extern int gTitleBindingChoices[][6];

#define BUTTON(i) gSharedState->bindings[gTitleOptionPlayer][layout][i]
#define CHOICE(i) gTitleBindingChoices[row][i]

void remapTitleBinding(int key, int row, int layout, int step) {
    int index, count, current, start, i;
    u16 temp;
    if (key == 0x8000 || key == 0x2000 || key == -1) {
        switch (BUTTON(13)) {
        case 0:
            BUTTON(13) = 2;
            BUTTON(2) = 0x8000;
            BUTTON(3) = 0x2000;
            BUTTON(4) = BUTTON(5) = 0;
            return;
        case 2:
            BUTTON(13) = 0;
            BUTTON(4) = 0x8000;
            BUTTON(5) = 0x2000;
            BUTTON(2) = 0;
            BUTTON(3) = 0;
            return;
        }
    }
    if (key == 0x4000 || key == 0x1000) {
        temp = BUTTON(0);
        BUTTON(0) = BUTTON(1);
        BUTTON(1) = temp;
        return;
    }
    for (count = 0; CHOICE(count) >= 0; count++) {}
    for (current = 0; current < 13; current++) {
        if (BUTTON(current) & key) break;
    }
    for (index = 0; index < count; index++) {
        if (CHOICE(index) == current) break;
    }
    if (index == count) return;
    index += step;
    if (index >= count) index = 0;
    if (index < 0) index = count - 1;
    start = index;
    for (i = 0; i < count - 1; i++) {
        if (step >= 0) {
            index = (start + i) % count;
        } else {
            index = start - i;
            if (index < 0) index += count;
        }
        BUTTON(CHOICE(index)) |= key;
        BUTTON(current) &= ~key;
        break;
    }
}
