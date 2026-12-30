typedef struct {
    int vertices, vertexCount, normals, normalCount, primitives, count, scale;
} GsModelOffsets;

void GsMapModelingData(int *data) {
    int pad[2]; /* FAKE(pad): preserve mapper frame */
    register GsModelOffsets *obj __asm__("$5"); /* FAKE(asm): advance the record pointer in a1 */
    int i, count;

    if (*data & 1)
        return;
    *data++ |= 1;
    i = 0;
    count = *data++;
    if (count <= 0)
        return;
    obj = (GsModelOffsets *)data;
    do {
        obj->vertices = (int)data + obj->vertices;
        obj->normals = (int)data + obj->normals;
        obj->primitives = (int)data + obj->primitives;
        i++;
        obj++;
    } while (i < count);
}
