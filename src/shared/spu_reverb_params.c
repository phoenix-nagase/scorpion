typedef struct {
    unsigned int mask;
    unsigned short values[32];
} ReverbParameters;

extern volatile unsigned short *gSpuRegisters;

int writeReverbParameters(ReverbParameters *params) {
    unsigned int mask = params->mask;
    int all = mask == 0;
    if (all || (mask & 0x1u)) gSpuRegisters[0xE0] = params->values[0];
    if (all || (mask & 0x2u)) gSpuRegisters[0xE1] = params->values[1];
    if (all || (mask & 0x4u)) gSpuRegisters[0xE2] = params->values[2];
    if (all || (mask & 0x8u)) gSpuRegisters[0xE3] = params->values[3];
    if (all || (mask & 0x10u)) gSpuRegisters[0xE4] = params->values[4];
    if (all || (mask & 0x20u)) gSpuRegisters[0xE5] = params->values[5];
    if (all || (mask & 0x40u)) gSpuRegisters[0xE6] = params->values[6];
    if (all || (mask & 0x80u)) gSpuRegisters[0xE7] = params->values[7];
    if (all || (mask & 0x100u)) gSpuRegisters[0xE8] = params->values[8];
    if (all || (mask & 0x200u)) gSpuRegisters[0xE9] = params->values[9];
    if (all || (mask & 0x400u)) gSpuRegisters[0xEA] = params->values[10];
    if (all || (mask & 0x800u)) gSpuRegisters[0xEB] = params->values[11];
    if (all || (mask & 0x1000u)) gSpuRegisters[0xEC] = params->values[12];
    if (all || (mask & 0x2000u)) gSpuRegisters[0xED] = params->values[13];
    if (all || (mask & 0x4000u)) gSpuRegisters[0xEE] = params->values[14];
    if (all || (mask & 0x8000u)) gSpuRegisters[0xEF] = params->values[15];
    if (all || (mask & 0x10000u)) gSpuRegisters[0xF0] = params->values[16];
    if (all || (mask & 0x20000u)) gSpuRegisters[0xF1] = params->values[17];
    if (all || (mask & 0x40000u)) gSpuRegisters[0xF2] = params->values[18];
    if (all || (mask & 0x80000u)) gSpuRegisters[0xF3] = params->values[19];
    if (all || (mask & 0x100000u)) gSpuRegisters[0xF4] = params->values[20];
    if (all || (mask & 0x200000u)) gSpuRegisters[0xF5] = params->values[21];
    if (all || (mask & 0x400000u)) gSpuRegisters[0xF6] = params->values[22];
    if (all || (mask & 0x800000u)) gSpuRegisters[0xF7] = params->values[23];
    if (all || (mask & 0x1000000u)) gSpuRegisters[0xF8] = params->values[24];
    if (all || (mask & 0x2000000u)) gSpuRegisters[0xF9] = params->values[25];
    if (all || (mask & 0x4000000u)) gSpuRegisters[0xFA] = params->values[26];
    if (all || (mask & 0x8000000u)) gSpuRegisters[0xFB] = params->values[27];
    if (all || (mask & 0x10000000u)) gSpuRegisters[0xFC] = params->values[28];
    if (all || (mask & 0x20000000u)) gSpuRegisters[0xFD] = params->values[29];
    if (all || (mask & 0x40000000u)) gSpuRegisters[0xFE] = params->values[30];
    if (all || (mask & 0x80000000u)) gSpuRegisters[0xFF] = params->values[31];
    return 0;
}
