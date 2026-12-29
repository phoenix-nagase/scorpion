#include "title_nav.h"

extern u16 gTitlePortPressed[];
extern TitleSound gScoreMoveSound, gScoreConfirmSound;
extern int gScoreConfirmationChoice, gScoreConfirmation;
extern const char gScoreYesLabel[], gScoreNoLabel[], gScoreCursor[];
extern void func_80032BF8(int, int, const char *);

int updateTitleConfirmation(void) {
    if (gTitlePortPressed[0] & 0x1000) {
        func_8004B2A8(gScoreMoveSound.a, gScoreMoveSound.b, 127, 127);
        gScoreConfirmationChoice--;
    }
    if (gTitlePortPressed[0] & 0x4000) {
        func_8004B2A8(gScoreMoveSound.a, gScoreMoveSound.b, 127, 127);
        gScoreConfirmationChoice++;
    }
    if (gScoreConfirmationChoice < 0) gScoreConfirmationChoice = 0;
    if (gScoreConfirmationChoice > 1) gScoreConfirmationChoice = 1;
    if (gTitlePortPressed[0] & 0x820) {
        func_8004B2A8(gScoreConfirmSound.a, gScoreConfirmSound.b, 127, 127);
        gScoreConfirmation = gScoreConfirmationChoice + 1;
        gScoreConfirmationChoice = 1;
        return gScoreConfirmation;
    }
    func_80032BF8(256, 300, gScoreYesLabel);
    func_80032BF8(256, 332, gScoreNoLabel);
    if (gScoreConfirmationChoice) func_80032BF8(256, 332, gScoreCursor);
    else func_80032BF8(256, 300, gScoreCursor);
    return 0;
}
