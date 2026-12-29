unsigned relocateSelectionTable(unsigned *table) {
    unsigned *base = table;
    unsigned count = *table++;
    unsigned i;
    unsigned pad; /* FAKE(pad): keep relocation stack frame */
    for (i = 0; i < count; i++, table++) {
        if (*table <= 0x80000000) *table += (unsigned)base;
    }
    return count;
}
