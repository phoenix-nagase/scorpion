#include "spu_state.h"

extern void spuControl(int, int, void *);

void setMasterVolume(short left, short right) {
    SoundState attr;
    attr.mask = 3;
    attr.mainLeft = left * 129;
    attr.mainRight = right * 129;
    spuControl(0, 0x100, &attr);
}
