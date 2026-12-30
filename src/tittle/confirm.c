#include "title_nav.h"

extern u16 gTitlePortPressed[];
extern TitleSound gScoreMoveSound, gScoreConfirmSound;
extern int gScoreConfirmationChoice, gScoreConfirmation;
extern const char gScoreYesLabel[], gScoreNoLabel[], gScoreCursor[];
extern void drawMenuText(int, int, const char *);

int updateTitleConfirmation(void) {
    if (gTitlePortPressed[0] & 0x1000) {
        playPackedCue(gScoreMoveSound.a, gScoreMoveSound.b, 127, 127);
        gScoreConfirmationChoice--;
    }
    if (gTitlePortPressed[0] & 0x4000) {
        playPackedCue(gScoreMoveSound.a, gScoreMoveSound.b, 127, 127);
        gScoreConfirmationChoice++;
    }
    if (gScoreConfirmationChoice < 0) gScoreConfirmationChoice = 0;
    if (gScoreConfirmationChoice > 1) gScoreConfirmationChoice = 1;
    if (gTitlePortPressed[0] & 0x820) {
        playPackedCue(gScoreConfirmSound.a, gScoreConfirmSound.b, 127, 127);
        gScoreConfirmation = gScoreConfirmationChoice + 1;
        gScoreConfirmationChoice = 1;
        return gScoreConfirmation;
    }
    drawMenuText(256, 300, gScoreYesLabel);
    drawMenuText(256, 332, gScoreNoLabel);
    if (gScoreConfirmationChoice) drawMenuText(256, 332, gScoreCursor);
    else drawMenuText(256, 300, gScoreCursor);
    return 0;
}
