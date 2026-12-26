/* GT PSP EBOOT 0x0034a9e0 - copy a 4x4 word matrix when input is present */
#include "r7_geom.h"

void geom_mat4_copy_wordwise_0034a9e0(GtMat4Raw *out, GtMat4Raw *in)
{
  u32 s4, s8, s12, s1, s5, s9, s13, s2, s6, s10, s14, s3, s7, s11, s15;
  if (in != 0)
  {
    s4 = in->v[4];
    s8 = in->v[8];
    s12 = in->v[12];
    s1 = in->v[1];
    s5 = in->v[5];
    s9 = in->v[9];
    s13 = in->v[13];
    s2 = in->v[2];
    s6 = in->v[6];
    s10 = in->v[10];
    s14 = in->v[14];
    s3 = in->v[3];
    s7 = in->v[7];
    s11 = in->v[11];
    s15 = in->v[15];
    out->v[0] = in->v[0];
    out->v[15] = s15;
    out->v[4] = s4;
    out->v[8] = s8;
    out->v[12] = s12;
    out->v[1] = s1;
    out->v[5] = s5;
    out->v[9] = s9;
    out->v[13] = s13;
    out->v[2] = s2;
    out->v[6] = s6;
    out->v[10] = s10;
    out->v[14] = s14;
    out->v[3] = s3;
    out->v[7] = s7;
    out->v[11] = s11;
  }
}
