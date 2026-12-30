#include "types.h"

typedef struct {
    int stage, plane, score, seconds;
} ScoreEntry;

extern ScoreEntry gScoreEntries[];
extern const char *gScorePlaneLabels[];
extern const char gScorePrefix[], gScoreTimeSeparator[], gScoreEmptyHours[];

extern void setSelectionFont(int, int, int, int, int, int, int, int, int, u8);
extern short drawSelectionString(int, int, const char *);
extern short drawSelectionDecimal(int, int, int, int, int);

extern const char gScoreStageHeader[], gScorePlaneHeader[], gScorePointsHeader[], gScoreTimeHeader[];

void drawScoreTable(int count, int selected) {
    int i;

    setSelectionFont(10, 0, 0, 64, 16, 0, 480, 4096, 0, 220);
    drawSelectionString(-192, -152, gScoreStageHeader);
    drawSelectionString(-112, -152, gScorePlaneHeader);
    drawSelectionString(0, -152, gScorePointsHeader);
    drawSelectionString(160, -152, gScoreTimeHeader);
    for (i = 0; i < 8; i++) {
        if (i >= count) break;
        if (i == selected) continue;
        setSelectionFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 110);
        drawSelectionString(-272, i * 32 - 128, gScorePrefix);
        setSelectionFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 110);
        drawSelectionDecimal(-208, i * 32 - 128, i + 1, 1, 0);
        setSelectionFont(10, 0, 32, 16, 32, 0, 480, 4096, 0, 110);
        drawSelectionDecimal(-176, i * 32 - 128, gScoreEntries[i].stage, 2, 0);
        setSelectionFont(10, 0, 24, 64, 24, 0, 480, 4096, 0, 110);
        drawSelectionString(-112, i * 32 - 124, gScorePlaneLabels[gScoreEntries[i].plane]);
        setSelectionFont(10, 0, 32, 16, 32, 0, 480, 4096, 0, 110);
        drawSelectionDecimal(-32, i * 32 - 128, gScoreEntries[i].score, 9, 0);
        drawSelectionString(176, i * 32 - 128, gScoreTimeSeparator);
        if (gScoreEntries[i].seconds / 3600) {
            drawSelectionDecimal(128, i * 32 - 128, gScoreEntries[i].seconds / 3600, 3, 0);
        } else {
            drawSelectionString(128, i * 32 - 128, gScoreEmptyHours);
        }
        drawSelectionDecimal(192, i * 32 - 128, gScoreEntries[i].seconds / 60 % 60, 2, 1);
        drawSelectionDecimal(240, i * 32 - 128, gScoreEntries[i].seconds % 60, 2, 1);
    }
}
