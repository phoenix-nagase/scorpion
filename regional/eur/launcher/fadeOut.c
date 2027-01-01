#include "fade.h"

int fadeOutScreen(void) {
    int unused[5];
    int level = 128 - (16 - gFadeOut) * 8;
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
    if (--gFadeOut == 0) {
        gFadeOut = 16;
        return 1;
    } else
        return 0;
}
