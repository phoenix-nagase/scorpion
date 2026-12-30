#include "../shared/gte_packet.h"

U *gsLitGT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH((void)0);
load:
    LOAD_FACE(4);
project:
    HIGH_VERTEX(old,x,verts); GTE_VERTEX(old);
    HIGH_VERTEX(old,y,verts); GTE_LOAD(2,old,0); GTE_LOAD(3,old,4);
    HIGH_VERTEX(old,z,verts); GTE_LOAD(4,old,0); GTE_LOAD(5,old,4);
    GTE_RUN("rtpt");
    bucket = ((signed char *)in)[3]; KEEP(bucket);
    a = 0x808080; KEEP(a);
    bucket <<= 24; KEEP(bucket);
    a |= bucket; GTE_WRITE(6,a);
    LOW_VERTEX(x,x,normals);
    LOW_VERTEX(y,y,normals);
    LOW_VERTEX(z,z,normals);
    GTE_STATUS(31,status); GTE_OP("nop");
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("nclip");
    GTE_READ(24,status); GTE_OP("nop");
    if (status <= 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("avsz3"); GTE_VERTICES(x,y,z);
    GTE_READ(7,bucket); GTE_OP("nop");
    GTE_OP("ncct");
    in += 7; KEEP(in);
    LINK_PACKET(9); DONE();
    LOAD_FACE(4);
    GTE_OP("nop");
    GTE_STORE(12,out,8);
    GTE_STORE(13,out,20);
    GTE_STORE(14,out,32);
    GTE_STORE(20,out,4);
    GTE_STORE(21,out,16);
    GTE_STORE(22,out,28);
    out += 20; KEEP(out);
    if (--count) goto project; /* FAKE(goto): reuse prefetched indices */
    goto finish; /* FAKE(goto): skip the rejected face path */
skip:
    in += 7; KEEP(in);
    out += 20; KEEP(out);
    if (--count) goto load; /* FAKE(goto): reload indices after rejection */
finish:
    KEEP(in); ret = in; KEEP(ret); return ret;
}

U *gsFogGT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH((void)0);
load:
    LOAD_FACE(4);
project:
    HIGH_VERTEX(old,x,verts); GTE_VERTEX(old);
    HIGH_VERTEX(old,y,verts); GTE_LOAD(2,old,0); GTE_LOAD(3,old,4);
    HIGH_VERTEX(old,z,verts); GTE_LOAD(4,old,0); GTE_LOAD(5,old,4);
    GTE_RUN("rtpt");
    bucket = ((signed char *)in)[3]; KEEP(bucket);
    a = 0x808080; KEEP(a);
    bucket <<= 24; KEEP(bucket);
    a |= bucket; GTE_WRITE(6,a);
    LOW_VERTEX(x,x,normals);
    LOW_VERTEX(y,y,normals);
    LOW_VERTEX(z,z,normals);
    GTE_STATUS(31,status); GTE_OP("nop");
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("nclip");
    GTE_READ(24,status); GTE_OP("nop");
    if (status <= 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("avsz3"); GTE_VERTICES(x,y,z);
    GTE_READ(7,bucket); GTE_OP("nop");
    GTE_OP("ncdt");
    in += 7; KEEP(in);
    LINK_PACKET(9); DONE();
    LOAD_FACE(4);
    GTE_OP("nop");
    GTE_STORE(12,out,8);
    GTE_STORE(13,out,20);
    GTE_STORE(14,out,32);
    GTE_STORE(20,out,4);
    GTE_STORE(21,out,16);
    GTE_STORE(22,out,28);
    out += 20; KEEP(out);
    if (--count) goto project; /* FAKE(goto): reuse prefetched indices */
    goto finish; /* FAKE(goto): skip the rejected face path */
skip:
    in += 7; KEEP(in);
    out += 20; KEEP(out);
    if (--count) goto load; /* FAKE(goto): reload indices after rejection */
finish:
    KEEP(in); ret = in; KEEP(ret); return ret;
}
