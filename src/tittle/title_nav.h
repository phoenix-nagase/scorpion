#ifndef TITLE_NAV_H
#define TITLE_NAV_H

#include "menu.h"
#include "title_sprite.h"

typedef struct { int left, right, choice; } TitleNav;
typedef struct { int a, b; } TitleSound;

extern unsigned gMenuPadPressed, gMenuPadEvents;
extern TitleNav gTitleNavigation[];
extern TitleSound gTitleMoveSound, gTitleSelectSound, gTitleExitSound, gTitleConfirmSound;
extern int gTitleChoiceTable[];
extern int gTitleOptionLinks[][4];
extern int gTitleChoiceData[];
extern int gTitleOptionPlayer;
extern void playPackedCue(int, int, int, int);
extern void cycleControllerBinding(int, int, int *, int);
extern void resetControllerBindings(int, int, int);

#endif
