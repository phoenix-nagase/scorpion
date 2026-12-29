#include "types.h"

s16 addLoaderText(u16, u16, u8 *);
extern u8 gLoaderButton800Line0[];
extern u8 gLoaderButton100Line0[];
extern u8 gLoaderButton1000Line0[];
extern u8 gLoaderButton4000Line0[];
extern u8 gLoaderButton8000Line0[];
extern u8 gLoaderButton2000Line0[];
extern u8 gLoaderButton10Line0[];
extern u8 gLoaderButton10Line1[];
extern u8 gLoaderButton40Line0[];
extern u8 gLoaderButton40Line1[];
extern u8 gLoaderButton80Line0[];
extern u8 gLoaderButton80Line1[];
extern u8 gLoaderButton20Line0[];
extern u8 gLoaderButton20Line1[];
extern u8 gLoaderButton4Line0[];
extern u8 gLoaderButton1Line0[];
extern u8 gLoaderButton8Line0[];
extern u8 gLoaderButton2Line0[];

void addLoaderButton(u16 x, u16 y, int button) {
    switch (button) {
    case 0x800:
        addLoaderText(x, y, gLoaderButton800Line0);
        break;
    case 0x100:
        addLoaderText(x, y, gLoaderButton100Line0);
        break;
    case 0x1000:
        addLoaderText(x, y, gLoaderButton1000Line0);
        break;
    case 0x4000:
        addLoaderText(x, y, gLoaderButton4000Line0);
        break;
    case 0x8000:
        addLoaderText(x, y, gLoaderButton8000Line0);
        break;
    case 0x2000:
        addLoaderText(x, y, gLoaderButton2000Line0);
        break;
    case 0x10:
        addLoaderText(x, y, gLoaderButton10Line0);
        addLoaderText(x, y + 8, gLoaderButton10Line1);
        break;
    case 0x40:
        addLoaderText(x, y, gLoaderButton40Line0);
        addLoaderText(x, y + 8, gLoaderButton40Line1);
        break;
    case 0x80:
        addLoaderText(x, y, gLoaderButton80Line0);
        addLoaderText(x, y + 8, gLoaderButton80Line1);
        break;
    case 0x20:
        addLoaderText(x, y, gLoaderButton20Line0);
        addLoaderText(x, y + 8, gLoaderButton20Line1);
        break;
    case 0x4:
        addLoaderText(x, y, gLoaderButton4Line0);
        break;
    case 0x1:
        addLoaderText(x, y, gLoaderButton1Line0);
        break;
    case 0x8:
        addLoaderText(x, y, gLoaderButton8Line0);
        break;
    case 0x2:
        addLoaderText(x, y, gLoaderButton2Line0);
        break;
    }
}
