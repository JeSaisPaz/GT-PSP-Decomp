/* GT PSP EBOOT 0x0034924c - multiply two 3x3 matrices */
#include "r7_geom.h"

void geom_mat3_mul_0034924c(GtMat3 * out, GtMat3 * a, GtMat3 * b)
{
  out->v[0] = (((a->v[0]) * (b->v[0])) + (a->v[3] * b->v[1])) + (a->v[6] * b->v[2]);
  out->v[3] = (((a->v[0]) * b->v[3]) + (a->v[3] * b->v[4])) + (a->v[6] * b->v[5]);
  out->v[6] = (((a->v[0]) * b->v[6]) + (a->v[3] * b->v[7])) + (a->v[6] * b->v[8]);
  out->v[1] = ((a->v[1] * (b->v[0])) + (a->v[4] * b->v[1])) + (a->v[7] * b->v[2]);
  out->v[4] = ((a->v[1] * b->v[3]) + (a->v[4] * b->v[4])) + (a->v[7] * b->v[5]);
  out->v[7] = ((a->v[1] * b->v[6]) + (a->v[4] * b->v[7])) + (a->v[7] * b->v[8]);
  out->v[2] = ((a->v[2] * (b->v[0])) + (a->v[5] * b->v[1])) + (a->v[8] * b->v[2]);
  out->v[5] = ((a->v[2] * b->v[3]) + (a->v[5] * b->v[4])) + (a->v[8] * b->v[5]);
  out->v[8] = ((a->v[2] * b->v[6]) + (a->v[5] * b->v[7])) + (a->v[8] * b->v[8]);
  return;
}
