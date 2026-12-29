#include "model_primitive.h"

extern void *gTmdVertices, *gTmdNormals, *gTmdPrimitives;

TmdPrimitive *ReadTMD(TmdPrimitive *prim) {
    TmdVector *vertices, *normals;
    int size = decodeTmdPrimitive(gTmdPrimitives, prim);
    if (size < 0)
        return 0;
    gTmdPrimitives = (u8 *)gTmdPrimitives + size;
    prim->vertices = vertices = gTmdVertices;
    prim->normals = normals = gTmdNormals;
    prim->normal[0].x = normals[prim->normalIndex[0]].x;
    prim->normal[0].y = normals[prim->normalIndex[0]].y;
    prim->normal[0].z = normals[prim->normalIndex[0]].z;
    prim->normal[1].x = normals[prim->normalIndex[1]].x;
    prim->normal[1].y = normals[prim->normalIndex[1]].y;
    prim->normal[1].z = normals[prim->normalIndex[1]].z;
    prim->normal[2].x = normals[prim->normalIndex[2]].x;
    prim->normal[2].y = normals[prim->normalIndex[2]].y;
    prim->normal[2].z = normals[prim->normalIndex[2]].z;
    prim->normal[3].x = normals[prim->normalIndex[3]].x;
    prim->normal[3].y = normals[prim->normalIndex[3]].y;
    prim->normal[3].z = normals[prim->normalIndex[3]].z;
    prim->vertex[0].x = vertices[prim->vertexIndex[0]].x;
    prim->vertex[0].y = vertices[prim->vertexIndex[0]].y;
    prim->vertex[0].z = vertices[prim->vertexIndex[0]].z;
    prim->vertex[1].x = vertices[prim->vertexIndex[1]].x;
    prim->vertex[1].y = vertices[prim->vertexIndex[1]].y;
    prim->vertex[1].z = vertices[prim->vertexIndex[1]].z;
    prim->vertex[2].x = vertices[prim->vertexIndex[2]].x;
    prim->vertex[2].y = vertices[prim->vertexIndex[2]].y;
    prim->vertex[2].z = vertices[prim->vertexIndex[2]].z;
    prim->vertex[3].x = vertices[prim->vertexIndex[3]].x;
    prim->vertex[3].y = vertices[prim->vertexIndex[3]].y;
    prim->vertex[3].z = vertices[prim->vertexIndex[3]].z;
    return prim;
}
