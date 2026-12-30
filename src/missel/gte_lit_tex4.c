#include "../shared/gte_packet.h"

U *gsLitGT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH((void)0);
load:
    LOAD_FACE(5);
project:
    HIGH_VERTEX(old,x,verts); GTE_VERTEX(old);
    HIGH_VERTEX(old,y,verts); GTE_LOAD(2,old,0); GTE_LOAD(3,old,4);
    HIGH_VERTEX(old,z,verts); GTE_LOAD(4,old,0); GTE_LOAD(5,old,4);
    GTE_RUN("rtpt");
    bucket = ((signed char *)in)[3]; KEEP(bucket);
    a = 0x808080; KEEP(a);
    bucket <<= 24; KEEP(bucket);
    a |= bucket; GTE_WRITE(6,a);
    old = in[8]; KEEP(old);
    LOW_VERTEX(x,x,normals);
    LOW_VERTEX(y,y,normals);
    LOW_VERTEX(z,z,normals);
    HIGH_VERTEX(b,old,verts); LOW_VERTEX(old,old,normals);
    GTE_STATUS(31,status); GTE_OP("nop");
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("nclip");
    GTE_VERTEX(b);
    GTE_READ(24,b); GTE_OP("nop");
    if ((int)b <= 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_STORE(12,out,8);
    GTE_STORE(13,out,20);
    GTE_STORE(14,out,32);
    GTE_RUN("rtps");
    GTE_LOAD(2,y,0); GTE_LOAD(3,y,4);
    GTE_LOAD(4,z,0); GTE_LOAD(5,z,4);
    GTE_STATUS(31,status);
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("avsz4"); GTE_VERTEX(old);
    GTE_READ(7,bucket); GTE_OP("nop");
    GTE_OP("nccs");
    GTE_STORE(22,out,40);
    GTE_VERTEX(x);
    GTE_OP("ncct");
    in += 9; KEEP(in);
    LINK_PACKET(12); DONE();
    LOAD_FACE(5);
    GTE_OP("nop");
    GTE_STORE(14,out,44);
    GTE_STORE(20,out,4);
    GTE_STORE(21,out,16);
    GTE_STORE(22,out,28);
    out += 26; KEEP(out);
    if (--count) goto project; /* FAKE(goto): reuse prefetched indices */
    goto finish; /* FAKE(goto): skip the rejected face path */
skip:
    in += 9; KEEP(in);
    out += 26; KEEP(out);
    if (--count) goto load; /* FAKE(goto): reload indices after rejection */
finish:
    KEEP(in); ret = in; KEEP(ret); return ret;
}

U *gsFogGT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH((void)0);
load:
    LOAD_FACE(5);
project:
    HIGH_VERTEX(old,x,verts); GTE_VERTEX(old);
    HIGH_VERTEX(old,y,verts); GTE_LOAD(2,old,0); GTE_LOAD(3,old,4);
    HIGH_VERTEX(old,z,verts); GTE_LOAD(4,old,0); GTE_LOAD(5,old,4);
    GTE_RUN("rtpt");
    bucket = ((signed char *)in)[3]; KEEP(bucket);
    a = 0x808080; KEEP(a);
    bucket <<= 24; KEEP(bucket);
    a |= bucket; GTE_WRITE(6,a);
    old = in[8]; KEEP(old);
    LOW_VERTEX(x,x,normals);
    LOW_VERTEX(y,y,normals);
    LOW_VERTEX(z,z,normals);
    HIGH_VERTEX(b,old,verts); LOW_VERTEX(old,old,normals);
    GTE_STATUS(31,status); GTE_OP("nop");
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("nclip");
    GTE_VERTEX(b);
    GTE_READ(24,b); GTE_OP("nop");
    if ((int)b <= 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_STORE(12,out,8);
    GTE_STORE(13,out,20);
    GTE_STORE(14,out,32);
    GTE_RUN("rtps");
    GTE_LOAD(2,y,0); GTE_LOAD(3,y,4);
    GTE_LOAD(4,z,0); GTE_LOAD(5,z,4);
    GTE_STATUS(31,status);
    if (status < 0) goto skip; /* FAKE(goto): common clipped face path */
    GTE_OP("avsz4"); GTE_VERTEX(old);
    GTE_READ(7,bucket); GTE_OP("nop");
    GTE_OP("ncds");
    GTE_STORE(22,out,40);
    GTE_VERTEX(x);
    GTE_OP("ncdt");
    in += 9; KEEP(in);
    LINK_PACKET(12); DONE();
    LOAD_FACE(5);
    GTE_OP("nop");
    GTE_STORE(14,out,44);
    GTE_STORE(20,out,4);
    GTE_STORE(21,out,16);
    GTE_STORE(22,out,28);
    out += 26; KEEP(out);
    if (--count) goto project; /* FAKE(goto): reuse prefetched indices */
    goto finish; /* FAKE(goto): skip the rejected face path */
skip:
    in += 9; KEEP(in);
    out += 26; KEEP(out);
    if (--count) goto load; /* FAKE(goto): reload indices after rejection */
finish:
    KEEP(in); ret = in; KEEP(ret); return ret;
}
