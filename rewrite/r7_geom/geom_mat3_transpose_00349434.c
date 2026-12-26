/* GT PSP EBOOT 0x00349434 - transpose a 3x3 matrix */
#include "r7_geom.h"

void geom_mat3_transpose_00349434(GtMat3 * out, GtMat3 * in)
{
  out->v[0] = in->v[0];
  out->v[3] = in->v[1];
  out->v[6] = in->v[2];
  out->v[1] = in->v[3];
  out->v[4] = in->v[4];
  out->v[7] = in->v[5];
  out->v[2] = in->v[6];
  out->v[5] = in->v[7];
  out->v[8] = in->v[8];
  return;
}
