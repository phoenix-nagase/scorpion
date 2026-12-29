#include "types.h"

typedef struct {
    int stage, plane, score, seconds;
} ScoreEntry;

extern ScoreEntry gScoreEntries[];
extern const char *gScorePlaneLabels[];
extern const char gScorePrefix[], gScoreTimeSeparator[], gScoreEmptyHours[];

extern void setTitleFont(int, short, short, short, short, short, short, short, int, u8);
extern u16 drawTitleString(int, int, const char *);
extern short drawTitleNumber(int, int, int, u16, u16);

extern const char gScoreStageHeader[], gScorePlaneHeader[], gScorePointsHeader[], gScoreTimeHeader[];

void drawScoreTable(int count, int selected) {
    int i;

    setTitleFont(10, 0, 0, 64, 16, 0, 480, 4096, 0, 220);
    drawTitleString(128, 88, gScoreStageHeader);
    drawTitleString(208, 88, gScorePlaneHeader);
    drawTitleString(320, 88, gScorePointsHeader);
    drawTitleString(480, 88, gScoreTimeHeader);
    for (i = 0; i < 8; i++) {
        if (i >= count) break;
        if (i == selected) continue;
        setTitleFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 110);
        drawTitleString(48, i * 32 + 112, gScorePrefix);
        setTitleFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 110);
        drawTitleNumber(112, i * 32 + 112, i + 1, 1, 0);
        setTitleFont(10, 0, 32, 16, 32, 0, 480, 4096, 0, 110);
        drawTitleNumber(144, i * 32 + 112, gScoreEntries[i].stage, 2, 0);
        setTitleFont(10, 0, 24, 64, 24, 0, 480, 4096, 0, 110);
        drawTitleString(208, i * 32 + 116, gScorePlaneLabels[gScoreEntries[i].plane]);
        setTitleFont(10, 0, 32, 16, 32, 0, 480, 4096, 0, 110);
        drawTitleNumber(288, i * 32 + 112, gScoreEntries[i].score, 9, 0);
        drawTitleString(496, i * 32 + 112, gScoreTimeSeparator);
        if (gScoreEntries[i].seconds / 3600) {
            drawTitleNumber(448, i * 32 + 112, gScoreEntries[i].seconds / 3600, 3, 0);
        } else {
            drawTitleString(448, i * 32 + 112, gScoreEmptyHours);
        }
        drawTitleNumber(512, i * 32 + 112, gScoreEntries[i].seconds / 60 % 60, 2, 1);
        drawTitleNumber(560, i * 32 + 112, gScoreEntries[i].seconds % 60, 2, 1);
    }
}
