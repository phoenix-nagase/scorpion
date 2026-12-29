#include "title_nav.h"

extern int gTitleOptionState, gTitleMenuState, gTitleRenderState;
extern short gTitleSequence;
extern unsigned gMenuPadHeld;
extern MenuEntry gTitleLabelList[];
extern char gTitleProgressText[], gTitleStartText[], gTitleAltStartText[];
extern TitleSound gTitleUnlockSound;
extern short func_80032BF8(short, short, const char *);
extern void stopSequence(short);
#define SOUND(e) playPackedCue(e.a, e.b, 127, 127)

int updateTitleMenu(MenuObject *obj) {
    int previous = obj->unknown;
    int choice;
    if (gSharedState->progress[4] & 0xe0000) {
        if (gSharedState->progress[4] & 0x20000) gTitleProgressText[8] = '1'; else gTitleProgressText[8] = '0';
        if (gSharedState->progress[4] & 0x40000) gTitleProgressText[7] = '1'; else gTitleProgressText[7] = '0';
        if (gSharedState->progress[4] & 0x80000) gTitleProgressText[6] = '1'; else gTitleProgressText[6] = '0';
        func_80032BF8(448, 32, gTitleProgressText);
    }
    switch (gTitleOptionState) {
    case 0:
        gTitleLabelList[0].flags |= 4;
        gTitleLabelList[1].flags |= 4;
        gTitleLabelList[2].flags |= 4;
        gTitleLabelList[5].flags &= ~4;
        gTitleLabelList[6].flags &= ~4;
        gTitleLabelList[7].flags &= ~4;
        if (gSharedState->flags[0]) func_80032BF8(370, 334, gTitleStartText);
        else func_80032BF8(370, 334, gTitleAltStartText);
        if (!(gMenuPadHeld & 0xF9FFF9FF)) {
            if (++gTitleMenuState >= 5400) {
                int *state = (int *)gSharedState;
                state[0] = 1;
                ((short *)state)[0x1be / 2] = 0x103;
                gTitleRenderState = 1;
                gTitleMenuState = 0;
                return 2;
            }
        } else gTitleMenuState = 0;
        if (gMenuPadPressed & 0x10001000) {
            if (--obj->unknown < 0) obj->unknown = 2;
        }
        if (gMenuPadPressed & 0x40004000) {
            if (++obj->unknown >= 3) obj->unknown = 0;
        }
        if (obj->unknown != previous) SOUND(gTitleMoveSound);
        previous = obj->unknown;
        if (gMenuPadEvents & 0x08200820) {
            if (previous == 0) {
                if ((gMenuPadEvents & 0x800) && (gMenuPadHeld & 8) && (gMenuPadHeld & 16) && !(gMenuPadHeld & 0xf1e7)) {
                    SOUND(gTitleUnlockSound);
                    gSharedState->flags[0] = 0;
                }
                if (gSharedState->flags[0]) {
                    int *state;
                    SOUND(gTitleSelectSound);
                    state = (int *)gSharedState;
                    state[0] = 0;
                    state[0x1c0 / 4] = 5;
                    gTitleRenderState = 1;
                    return 2;
                }
                gTitleOptionState++;
                return 2;
            }
            if (obj->unknown == 2) stopSequence(gTitleSequence);
            obj->parent->state = obj->unknown;
            ADVANCE();
        }
        choice = obj->unknown;
        if (choice == 2) choice = 3;
        ((MenuEntry *)obj->parts)->rest[1] = choice;
        break;
    case 1:
        obj->unknown = 1;
        previous = 1;
        gTitleOptionState++;
        /* fall through */
    case 2:
        gTitleLabelList[0].flags &= ~4;
        gTitleLabelList[1].flags &= ~4;
        gTitleLabelList[2].flags &= ~4;
        gTitleLabelList[5].flags |= 4;
        gTitleLabelList[6].flags |= 4;
        gTitleLabelList[7].flags |= 4;
        if (gMenuPadPressed & 0x10001000) {
            if (--obj->unknown < 0) obj->unknown = 2;
        }
        if (gMenuPadPressed & 0x40004000) {
            if (++obj->unknown >= 3) obj->unknown = 0;
        }
        if (obj->unknown != previous) SOUND(gTitleMoveSound);
        if (gMenuPadEvents & 0x08200820) {
            SOUND(gTitleSelectSound);
            gSharedState->field11C = obj->unknown;
            gSharedState->unknown[0] = 6;
            gTitleRenderState = 1;
            return 2;
        }
        if (gMenuPadEvents & 0x00500050) {
            SOUND(gTitleExitSound);
            obj->unknown = 0;
            gTitleOptionState = 0;
            return 2;
        }
        ((MenuEntry *)obj->parts)->rest[1] = obj->unknown;
        break;
    }
    return 2;
}
