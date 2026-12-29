#include "types.h"

typedef struct {
    u8 pad[0x11C];
    int mode;
    u8 unused[0x28];
    unsigned flags;
    u8 reserved[0x7E];
    s16 list[21];
} LoaderFileState;

extern LoaderFileState *gLoaderState;
int gCodeLetterCount;
s16 *gLoaderAppend;
void appendLoaderResources(unsigned, s16 *);

void queueLoaderFiles(int program, int player, int wing, int stage, int variant) {
    s16 intro[] = {256};
    s16 menu[] = {257};
    s16 menuPair[] = {10, 11};
    s16 stagePair[] = {8, 9};
    s16 common[] = {7};
    s16 models[][16] = {
        {28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43},
        {60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75},
    };
    s16 altModels[][16] = {
        {92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107},
        {124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139},
    };
    s16 textures[][16] = {
        {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27},
        {44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59},
    };
    s16 altTextures[][16] = {
        {76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91},
        {108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123},
    };
    s16 scenes[][2] = {
        {141, 143},
        {147, 149},
        {153, 155},
        {159, 161},
        {165, 167},
        {171, 173},
        {177, 179},
        {183, 185},
        {191, 193},
        {199, 201},
        {205, 207},
        {211, 213},
        {219, 221},
        {227, 229},
        {233, 235},
        {241, 243},
        {247, 249},
        {253, 255},
    };
    /* Negative first entries group the next two resource IDs in a single request. */
    s16 groups[][3] = {
        {-32766, 140, 142},
        {-32766, 146, 148},
        {-32766, 152, 154},
        {-32766, 158, 160},
        {-32766, 164, 166},
        {-32766, 170, 172},
        {-32766, 176, 178},
        {-32766, 182, 184},
        {-32766, 190, 192},
        {-32766, 198, 200},
        {-32766, 204, 206},
        {-32766, 210, 212},
        {-32766, 218, 220},
        {-32766, 226, 228},
        {-32766, 232, 234},
        {-32766, 240, 242},
        {-32766, 246, 248},
        {-32766, 252, 254},
    };
    s16 music[][2] = {
        {144, 144},
        {150, 150},
        {156, 156},
        {162, 162},
        {168, 168},
        {174, 174},
        {180, 180},
        {186, 187},
        {194, 195},
        {202, 202},
        {208, 208},
        {214, 215},
        {222, 223},
        {230, 230},
        {236, 237},
        {244, 244},
        {250, 250},
    };
    s16 altMusic[][2] = {
        {145, 145},
        {151, 151},
        {157, 157},
        {163, 163},
        {169, 169},
        {175, 175},
        {181, 181},
        {188, 189},
        {196, 197},
        {203, 203},
        {209, 209},
        {216, 217},
        {224, 225},
        {231, 231},
        {238, 239},
        {245, 245},
        {251, 251},
    };

    gLoaderAppend = gLoaderState->list;
    switch (program) {
    case 1:
        gCodeLetterCount = 4;
        appendLoaderResources(1, intro);
        appendLoaderResources(2, menuPair);
        appendLoaderResources(1, menu);
        break;
    case 2:
        gCodeLetterCount = 8;
        if (gLoaderState->flags & 0x200000)
            appendLoaderResources(1, &altModels[0][player]);
        else
            appendLoaderResources(1, &models[0][player]);
        if (wing >= 0) {
            /* FAKE(asm): keep the flag mask inside the wingman branch. */
            __asm__ volatile("" : : : "$3");
            if (gLoaderState->flags & 0x400000)
                appendLoaderResources(1, &altModels[1][wing]);
            else
                appendLoaderResources(1, &models[1][wing]);
            gCodeLetterCount++;
        }
        appendLoaderResources(2, scenes[stage]);
        appendLoaderResources(2, stagePair);
        if (gLoaderState->flags & 0x200000)
            appendLoaderResources(1, &altTextures[0][player]);
        else
            appendLoaderResources(1, &textures[0][player]);
        if (wing >= 0) {
            /* FAKE(asm): keep the flag mask inside the wingman branch. */
            __asm__ volatile("" : : : "$3");
            if (gLoaderState->flags & 0x400000)
                appendLoaderResources(1, &altTextures[1][wing]);
            else
                appendLoaderResources(1, &textures[1][wing]);
            gCodeLetterCount++;
        }
        appendLoaderResources(3, groups[stage]);
        if (gLoaderState->mode == 2)
            appendLoaderResources(1, &altMusic[stage][variant]);
        else
            appendLoaderResources(1, &music[stage][variant]);
        appendLoaderResources(1, common);
        break;
    case 3:
        gCodeLetterCount = 5;
        appendLoaderResources(2, scenes[17]);
        appendLoaderResources(2, stagePair);
        appendLoaderResources(3, groups[17]);
        break;
    }
}
