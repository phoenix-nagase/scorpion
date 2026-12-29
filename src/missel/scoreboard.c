#include "types.h"

typedef struct {
    int stage, plane, score, seconds;
} ScoreEntry;

extern ScoreEntry gScoreEntries[];
extern const char *gScorePlaneLabels[];
extern const char gScorePrefix[], gScoreTimeSeparator[], gScoreEmptyHours[];

extern void func_8003F638(int, int, int, int, int, int, int, int, int, u8);
extern short func_8003F680(int, int, const char *);
extern short func_8003F8B0(int, int, int, int, int);

extern const char gScoreStageHeader[], gScorePlaneHeader[], gScorePointsHeader[], gScoreTimeHeader[];

void drawScoreTable(int count, int selected) {
    int i;

    func_8003F638(10, 0, 0, 64, 16, 0, 480, 4096, 0, 220);
    func_8003F680(-192, -152, gScoreStageHeader);
    func_8003F680(-112, -152, gScorePlaneHeader);
    func_8003F680(0, -152, gScorePointsHeader);
    func_8003F680(160, -152, gScoreTimeHeader);
    for (i = 0; i < 8; i++) {
        if (i >= count) break;
        if (i == selected) continue;
        func_8003F638(10, 0, 0, 32, 16, 0, 480, 8192, 0, 110);
        func_8003F680(-272, i * 32 - 128, gScorePrefix);
        func_8003F638(10, 128, 16, 8, 16, 0, 480, 8192, 0, 110);
        func_8003F8B0(-208, i * 32 - 128, i + 1, 1, 0);
        func_8003F638(10, 0, 32, 16, 32, 0, 480, 4096, 0, 110);
        func_8003F8B0(-176, i * 32 - 128, gScoreEntries[i].stage, 2, 0);
        func_8003F638(10, 0, 24, 64, 24, 0, 480, 4096, 0, 110);
        func_8003F680(-112, i * 32 - 124, gScorePlaneLabels[gScoreEntries[i].plane]);
        func_8003F638(10, 0, 32, 16, 32, 0, 480, 4096, 0, 110);
        func_8003F8B0(-32, i * 32 - 128, gScoreEntries[i].score, 9, 0);
        func_8003F680(176, i * 32 - 128, gScoreTimeSeparator);
        if (gScoreEntries[i].seconds / 3600) {
            func_8003F8B0(128, i * 32 - 128, gScoreEntries[i].seconds / 3600, 3, 0);
        } else {
            func_8003F680(128, i * 32 - 128, gScoreEmptyHours);
        }
        func_8003F8B0(192, i * 32 - 128, gScoreEntries[i].seconds / 60 % 60, 2, 1);
        func_8003F8B0(240, i * 32 - 128, gScoreEntries[i].seconds % 60, 2, 1);
    }
}
