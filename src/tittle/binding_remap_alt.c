#include "title_nav.h"

extern int gTitleBindingChoicesAlt[][12];

#define BUTTON(i) gSharedState->bindings[gTitleOptionPlayer][layout][i]
#define CHOICE(i) gTitleBindingChoicesAlt[row][i]

void remapTitleBindingAlt(int key, int row, int layout, int step) {
    int index, count, current;
    u16 temp;
    int target;
    if (key == 0x4000 || key == 0x1000) {
        temp = BUTTON(0);
        BUTTON(0) = BUTTON(1);
        BUTTON(1) = temp;
        return;
    }
    for (count = 0; CHOICE(count) >= 0; count++) {}
    for (current = 0; current < 14; current++) {
        if (BUTTON(current) & key) break;
    }
    for (index = 0; index < count; index++) {
        if (CHOICE(index) == current) break;
    }
    if (index == count) return;
    index += step;
    if (index == count) index = 0;
    if (index < 0) index = count - 1;
    if (key == 0x8000 || key == 0x2000) {
        target = CHOICE(index);
        if (target < 2) return;
        __asm__(""); /* FAKE(asm): leave branch delay slot empty */
        if (target < 4) {
            BUTTON(2) |= 0x8000;
            BUTTON(3) |= 0x2000;
            BUTTON(4) &= ~0x8000;
            BUTTON(5) &= ~0x2000;
        } else if (target < 6) {
            BUTTON(4) |= 0x8000;
            BUTTON(5) |= 0x2000;
            BUTTON(2) &= ~0x8000;
            BUTTON(3) &= ~0x2000;
        }
        return;
    }
    BUTTON(CHOICE(index)) |= key;
    BUTTON(current) &= ~key;
}
