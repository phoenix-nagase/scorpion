#include "spu_state.h"

extern void spuControl(int, int, void *);

void setInputVolume(unsigned char input, short left, short right) {
    SoundState attr;
    if (input == 0) {
        attr.mask = 0x30;
        if (left > 127) left = 127;
        if (right > 127) right = 127;
        attr.cdLeft = left * 32767 / 127;
        attr.cdRight = right * 32767 / 127;
    }
    if (input == 1) {
        attr.mask = 0xc0;
        if (left > 127) left = 127;
        if (right > 127) right = 127;
        attr.extLeft = left * 32767 / 127;
        attr.extRight = right * 32767 / 127;
    }
    spuControl(0, 0x100, &attr);
}
