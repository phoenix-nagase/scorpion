#include "fade.h"

int fadeScreen(void) {
    int unused[5];
    int level = 128 - gFade * 8;
    Sprite *left, *middle, *right;
    COLOR(0);
    left = gSprites[0];
    middle = left + 2;
    COLORP(middle);
    right = left + 4;
    COLORP(right);
    QUEUEP(0, left);
    QUEUEP(1, middle);
    QUEUEP(2, right);
    if (--gFade) {
        __asm__ volatile("");
        return 0;
    } else {
        gFade = 16;
        return 1;
    }
}
