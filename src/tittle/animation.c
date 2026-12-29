#include "menu_script.h"

extern int *gMenuResources[];
extern void func_8002940C(int *);
extern int gMenuLevel;

int menuSetValue(MenuObject *item, int value) {
    item->value = value * 256;
    ADVANCE();
    return 1;
}

int menuWait(MenuObject *item, int ticks) {
    if (gMenuScript->counter < ticks) {
        gMenuScript->counter++;
    } else {
        gMenuScript->counter = 0;
        ADVANCE();
    }
    return 2;
}

int menuRunResource(MenuObject *item, int index) {
    func_8002940C(gMenuResources[index]);
    ADVANCE();
    return 1;
}

int menuSetOffset(MenuObject *item, int axis, int x, int y) {
    switch (axis) {
    case 0:
        item->offsetX = x * 256;
        break;
    case 2:
        item->offsetX = x * 256;
        /* fall through */
    case 1:
        item->offsetY = y * 256;
        break;
    }
    ADVANCE();
    return 1;
}

int menuYield(MenuObject *item) {
    return 2;
}

int menuSetLevel(MenuObject *item, int level) {
    gMenuLevel = level * 256;
    ADVANCE();
    return 1;
}

int menuRaiseLevel(MenuObject *item, int target, int step) {
    target *= 256;
    if (gMenuLevel < target) {
        gMenuLevel += step;
    } else {
        gMenuLevel = target;
        ADVANCE();
    }
    return 2;
}

int menuLowerLevel(MenuObject *item, int target, int step) {
    target *= 256;
    if (gMenuLevel > target) {
        gMenuLevel -= step;
        if (gMenuLevel < 0) {
            gMenuLevel = target;
        }
    } else {
        gMenuLevel = target;
        ADVANCE();
    }
    return 2;
}

int menuIncreasePosition(MenuObject *item, int axis, int target, int step) {
    target *= 256;
    switch (axis) {
    case 0:
        if (item->x < target) {
            item->x += step;
        } else {
            ADVANCE();
        }
        break;
    case 1:
        if (item->y < target) {
            item->y += step;
        } else {
            ADVANCE();
        }
        break;
    case 2:
        if (item->x < target || item->y < target) {
            item->x += step;
            item->y += step;
        } else {
            ADVANCE();
        }
        break;
    }
    return 2;
}

int menuDecreasePosition(MenuObject *item, int axis, int target, int step) {
    target *= 256;
    switch (axis) {
    case 0:
        if (item->x > target) {
            item->x -= step;
            if (item->x < 0) {
                item->x = 0;
            }
        } else {
            ADVANCE();
        }
        break;
    case 1:
        if (item->y > target) {
            item->y -= step;
            if (item->y < 0) {
                item->y = 0;
            }
        } else {
            ADVANCE();
        }
        break;
    case 2:
        if (item->x > target || item->y > target) {
            item->x -= step;
            if (item->x < 0) {
                item->x = 0;
            }
            item->y -= step;
            if (item->y < 0) {
                item->y = 0;
            }
        } else {
            ADVANCE();
        }
        break;
    }
    return 2;
}

int menuStepX(MenuObject *item, int target, int step) {
    item->offsetX += step;
    if (step >= 0) {
        if (item->offsetX >= target * 256) {
            ADVANCE();
        }
    } else if (item->offsetX <= target * 256) {
        ADVANCE();
    }
    return 2;
}

int menuStepY(MenuObject *item, int target, int step) {
    item->offsetY += step;
    if (step >= 0) {
        if (item->offsetY >= target * 256) {
            ADVANCE();
        }
    } else if (item->offsetY <= target * 256) {
        ADVANCE();
    }
    return 2;
}

int menuWaitForYMin(MenuObject *item, int index, int limit) {
    if (gMenuObjects[index].offsetY >= limit * 256) {
        ADVANCE();
    }
    return 2;
}

int menuWaitForYMax(MenuObject *item, int index, int limit) {
    if (gMenuObjects[index].offsetY <= limit * 256) {
        ADVANCE();
    }
    return 2;
}

int menuWaitForValueMin(MenuObject *item, int index, int limit) {
    if (gMenuObjects[index].value >= limit * 256) {
        ADVANCE();
    }
    return 2;
}

int menuWaitForValueMax(MenuObject *item, int index, int limit) {
    if (gMenuObjects[index].value <= limit * 256) {
        ADVANCE();
    }
    return 2;
}

int menuRaiseValue(MenuObject *item, int target, int step) {
    if (item->value < target * 256) {
        item->value += step;
    } else {
        ADVANCE();
    }
    return 2;
}

int menuLowerValue(MenuObject *item, int target, int step) {
    if (item->value > target * 256) {
        item->value -= step;
        if (item->value < target) {
            item->value = target;
        }
    } else {
        ADVANCE();
    }
    return 2;
}
