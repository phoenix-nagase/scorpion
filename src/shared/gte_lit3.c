#include "gte_packet.h"

U *gsLitG3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH((void)0);
load:
    LOAD_FACE(2);
project:
    HIGH_VERTEX(old,x,verts); GTE_VERTEX(old);
    HIGH_VERTEX(old,y,verts); GTE_LOAD(2,old,0); GTE_LOAD(3,old,4);
    HIGH_VERTEX(old,z,verts); GTE_LOAD(4,old,0); GTE_LOAD(5,old,4);
    GTE_RUN("rtpt");
    LOW_VERTEX(x,x,normals);
    LOW_VERTEX(y,y,normals);
    LOW_VERTEX(z,z,normals);
    GTE_STATUS(31,status); GTE_OP("nop");
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("nclip");
    bucket = gGsFlag30; old = in[1]; TWO(bucket,old);
    bucket <<= 25; KEEP(bucket); old |= bucket;
    GTE_WRITE(6,old);
    GTE_READ(24,status); GTE_OP("nop");
    if (status <= 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("avsz3"); GTE_VERTICES(x,y,z);
    GTE_READ(7,bucket); GTE_OP("nop");
    GTE_OP("ncct");
    in += 5; KEEP(in);
    LINK_PACKET(6); DONE();
    LOAD_FACE(2);
    GTE_OP("nop");
    GTE_STORE(12,out,8);
    GTE_STORE(13,out,16);
    GTE_STORE(14,out,24);
    GTE_STORE(20,out,4);
    GTE_STORE(21,out,12);
    GTE_STORE(22,out,20);
    out += 7; KEEP(out);
    if (--count) goto project; /* FAKE(goto): reuse prefetched indices */
    goto finish; /* FAKE(goto): skip the rejected face path */
skip:
    in += 5; KEEP(in);
    if (--count) goto load; /* FAKE(goto): reload indices after rejection */
finish:
    RETURN_PACKET();
}

U *gsFogG3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH((void)0);
load:
    LOAD_FACE(2);
project:
    HIGH_VERTEX(old,x,verts); GTE_VERTEX(old);
    HIGH_VERTEX(old,y,verts); GTE_LOAD(2,old,0); GTE_LOAD(3,old,4);
    HIGH_VERTEX(old,z,verts); GTE_LOAD(4,old,0); GTE_LOAD(5,old,4);
    GTE_RUN("rtpt");
    LOW_VERTEX(x,x,normals);
    LOW_VERTEX(y,y,normals);
    LOW_VERTEX(z,z,normals);
    GTE_STATUS(31,status); GTE_OP("nop");
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("nclip");
    bucket = gGsFlag30; old = in[1]; TWO(bucket,old);
    bucket <<= 25; KEEP(bucket); old |= bucket;
    GTE_WRITE(6,old);
    GTE_READ(24,status); GTE_OP("nop");
    if (status <= 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("avsz3"); GTE_VERTICES(x,y,z);
    GTE_READ(7,bucket); GTE_OP("nop");
    GTE_OP("ncdt");
    in += 5; KEEP(in);
    LINK_PACKET(6); DONE();
    LOAD_FACE(2);
    GTE_OP("nop");
    GTE_STORE(12,out,8);
    GTE_STORE(13,out,16);
    GTE_STORE(14,out,24);
    GTE_STORE(20,out,4);
    GTE_STORE(21,out,12);
    GTE_STORE(22,out,20);
    out += 7; KEEP(out);
    if (--count) goto project; /* FAKE(goto): reuse prefetched indices */
    goto finish; /* FAKE(goto): skip the rejected face path */
skip:
    in += 5; KEEP(in);
    if (--count) goto load; /* FAKE(goto): reload indices after rejection */
finish:
    RETURN_PACKET();
}
