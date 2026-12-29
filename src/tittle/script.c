#include "menu_script.h"

int menuWaitForState(MenuObject *item) {
    if (item->state >= 0) {
        ADVANCE();
    }
    return 2;
}

int menuResetState(MenuObject *item) {
    item->state = -1;
    ADVANCE();
    return 1;
}

extern int gMenuScriptError;

int menuSetState(MenuObject *item, int mode, int state, int index) {
    switch (mode) {
    case 0:
        item->state = state;
        break;
    case 1:
        item->parent->state = state;
        break;
    case 3:
        gMenuObjects[index].state = state;
        break;
    case 4:
        item->parent->state = item->state;
        break;
    }
    ADVANCE();
    return 1;
}

int menuNextScript(MenuObject *item) {
    if (item->script->next == 0) {
        gMenuScriptError = 9;
    } else {
        item->script = item->script->next;
        gMenuScript->pc = 0;
    }
    return 2;
}

extern unsigned int gMenuPadHeld;
extern unsigned int gMenuPadEvents;
extern unsigned int gMenuPadPressed;

int menuWaitForPad(MenuObject *item, int mode, int players, unsigned int buttons) {
    unsigned int mask = 0;
    unsigned int pad = (unsigned int)item; /* FAKE(expr): original fallback for unknown modes */

    if (players & 1) {
        mask |= buttons;
    }
    if (players & 2) {
        mask |= buttons << 16;
    }
    switch (mode) {
    case 0:
        pad = gMenuPadHeld;
        break;
    case 1:
        pad = gMenuPadEvents;
        break;
    case 2:
        pad = gMenuPadPressed;
        break;
    }
    if (pad & mask) {
        ADVANCE();
    }
    return 2;
}

int menuSetObjectFlags(MenuObject *item, int index, unsigned int mask) {
    gMenuObjects[index].flags |= mask;
    ADVANCE();
    return 1;
}

int menuClearObjectFlags(MenuObject *item, int index, unsigned int mask) {
    MenuChain *chain;
    MenuScript *script;

    gMenuObjects[index].flags &= ~mask;
    if (mask & 2) {
        gMenuObjects[index].state = -1;
        gMenuObjects[index].script = gMenuObjects[index].first;
        for (chain = gMenuObjects[index].first; chain; chain = chain->next) {
            for (script = chain->head; script; script = script->next) {
                script->counter = 0;
                script->pc = 0;
                script->loopCount = -1;
                script->loopStart = -1;
            }
        }
    }
    ADVANCE();
    return 1;
}

int menuSetFlags(MenuObject *item, unsigned int mask) {
    item->flags |= mask;
    ADVANCE();
    return 1;
}

int menuClearFlags(MenuObject *item, unsigned int mask) {
    item->flags &= ~mask;
    ADVANCE();
    return 1;
}

extern int gMenuVectorX;
extern int gMenuVectorY;
extern int gMenuVectorZ;

int menuBeginLoop(MenuObject *item, int count) {
    gMenuScript->loopStart = gMenuScript->pc + 2;
    gMenuScript->loopCount = count;
    ADVANCE();
    return 1;
}

int menuEndLoop(MenuObject *item) {
    if (gMenuScript->loopCount == 0) {
        gMenuScript->loopStart = -1;
        gMenuScript->loopCount = -1;
        ADVANCE();
        return 1;
    }
    if (gMenuScript->loopCount > 0) {
        gMenuScript->loopCount--;
    }
    if (gMenuScript->loopStart >= 0) {
        gMenuScript->pc = gMenuScript->loopStart;
    } else {
        gMenuScriptError = 6;
    }
    return 2;
}

int menuSetVector(MenuObject *item, int x, int y, int z) {
    gMenuVectorX = x * 256;
    gMenuVectorY = y * 256;
    gMenuVectorZ = z * 256;
    ADVANCE();
    return 1;
}

int menuSetPosition(MenuObject *item, int x, int y) {
    item->x = x * 256;
    item->y = y * 256;
    ADVANCE();
    return 1;
}

typedef struct {
    int x;
    int y;
    int unknown[6];
    short dx;
    short dy;
    int rest[2];
} MenuPart;

typedef struct {
    int flags;
    int x;
    int y;
    int unknown;
} MenuEntry16;

int menuSetOrigin(MenuObject *item, int x, int y) {
    int i;
    if (item->mode == 2 || item->mode == 4) {
        MenuPart *parts = item->parts;
        for (i = 0; i < item->count; i++) {
            parts[i].dx = x - parts[i].x;
            parts[i].dy = y - parts[i].y;
        }
    }
    ADVANCE();
    return 1;
}

int menuSetPartPosition(MenuObject *item, int index, int x, int y) {
    switch (item->mode) {
    case 2:
    case 4:
        if (index < item->count) {
            ((MenuPart *)item->parts)[index].x = x;
            ((MenuPart *)item->parts)[index].y = y;
        } else {
            gMenuScriptError = 4;
        }
        break;
    case 6:
        if (index < item->count) {
            ((MenuEntry16 *)item->parts)[index].x = x;
            ((MenuEntry16 *)item->parts)[index].y = y;
        } else {
            gMenuScriptError = 4;
        }
        break;
    default:
        gMenuScriptError = 4;
        break;
    }
    ADVANCE();
    return 1;
}

int menuMoveFromPad(MenuObject *item, int players) {
    unsigned int mask = 0;
    if (players & 1) {
        mask |= 1;
    }
    if (players & 2) {
        mask |= 0x10000;
    }
    if (gMenuPadHeld & (mask << 7)) {
        if (gMenuPadHeld & (mask << 12)) {
            item->offsetY -= 256;
        }
        if (gMenuPadHeld & (mask << 14)) {
            item->offsetY += 256;
        }
        if (gMenuPadHeld & (mask << 15)) {
            item->offsetX -= 256;
        }
        if (gMenuPadHeld & (mask << 13)) {
            item->offsetX += 256;
        }
    } else {
        if (gMenuPadPressed & (mask << 12)) {
            item->offsetY -= 256;
        }
        if (gMenuPadPressed & (mask << 14)) {
            item->offsetY += 256;
        }
        if (gMenuPadPressed & (mask << 15)) {
            item->offsetX -= 256;
        }
        if (gMenuPadPressed & (mask << 13)) {
            item->offsetX += 256;
        }
    }
    return 2;
}

extern int gTitleCounter, gTitleStat0, gTitleStat1, gTitleStat2, gTitleStat3, gTitleStat4;

int menuSetChannel(MenuObject *item, int channel, int value) {
    switch (channel) {
    case 0:
        gTitleCounter = value;
        break;
    case 1:
        gTitleStat0 = value;
        break;
    case 2:
        gTitleStat1 = value;
        break;
    case 3:
        gTitleStat2 = value;
        break;
    case 4:
        gTitleStat3 = value;
        break;
    case 5:
        gTitleStat4 = value;
        break;
    default:
        gMenuScriptError = 3;
        break;
    }
    ADVANCE();
    return 1;
}
