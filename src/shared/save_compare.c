int saveDataDiffers(const unsigned int *a, const unsigned int *b) {
    unsigned int i;

    for (i = 0; i < 0x3FB; i++) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}
