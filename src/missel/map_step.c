#include "campaign.h"
typedef struct {short x, y, width, height; int rest[15];} MapView;
extern MapView gMapViews[];
extern unsigned gSelectionViewOrder[];
extern short gSelectionSequence, gSelectionNextMode, gSelectionNextScreen;
extern int gFileWriteMode;
extern void stopSequence(short), setSequenceVolume(short, int, int), fadeSequence(short, int, int);
#define VIEW gMapViews[gSelectionViewOrder[0]]

extern int gSelectionMusicRequest;
int gMapStep, gMapDelay, gMapResult;
extern void initSelectionMap(void);
extern int updateMapChoice(void);

#ifdef REGION_EUR
#define VIEW_TOP 3
#else
#define VIEW_TOP 0
#endif

#define RESET_VIEWS() \
        gMapViews[0].x = 0; \
        gMapViews[0].y = VIEW_TOP; \
        gMapViews[0].width = 640; \
        gMapViews[0].height = 480 - VIEW_TOP; \
        gMapViews[1].x = 0; \
        gMapViews[1].y = VIEW_TOP; \
        gMapViews[1].width = 640; \
        gMapViews[1].height = 480 - VIEW_TOP

int stepSelectionMap(void) {
#ifdef REGION_EUR
    volatile int pad[2]; /* FAKE(pad): preserve the European map step's 32-byte frame */
#endif
    if (gMapResult) {
        int result = gMapResult;
        if (!gMapDelay) gMapDelay = 8;
        if (--gMapDelay) return 0;
        gMapResult = 0;
        gMapDelay = 0;
        return result;
    }
    switch (gMapStep) {
    case 0:
        gMapStep++;
        initSelectionMap();
        VIEW.x = 8;
        VIEW.y = 32;
        VIEW.width = 624;
        VIEW.height = 424;
        break;
    case 1:
        gMapStep += updateMapChoice();
        break;
    case 2:
        gMapResult = 1;
        gMapStep = 0;
        RESET_VIEWS();
        break;
    case 3:
        stopSequence(gSelectionSequence);
        gMapResult = -1;
        gMapStep = 0;
        RESET_VIEWS();
        break;
    case 4:
        gMapStep = 0;
        RESET_VIEWS();
        break;
    case 5:
        setSequenceVolume(gSelectionSequence, 0, 0);
        gFileWriteMode = 1;
        gMapResult = 5;
        gMapStep = 0;
        RESET_VIEWS();
        break;
    case 6:
        setSequenceVolume(gSelectionSequence, 0, 0);
        gMapResult = 5;
        gMapStep = 0;
        gFileWriteMode = 0;
        RESET_VIEWS();
        break;
    case 7:
        fadeSequence(gSelectionSequence, 127, 8);
        gSelectionNextMode = 4;
        gSelectionNextScreen = 4;
        gMapResult = 3;
        gMapStep = 0;
        RESET_VIEWS();
        break;
    }
    return 0;
}
