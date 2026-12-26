/* GT PSP EBOOT 0x00348fd8 - multiply two 2x2 matrices */
#include "r7_geom.h"

void geom_mat2_mul_00348fd8(GtMat2 * out, GtMat2 * left, GtMat2 * right)
{
  out->v[0] = ((left->v[0]) * (right->v[0])) + (left->v[2] * right->v[1]);
  out->v[2] = ((left->v[0]) * right->v[2]) + (left->v[2] * right->v[3]);
  out->v[1] = (left->v[1] * (right->v[0])) + (left->v[3] * right->v[1]);
  out->v[3] = (left->v[1] * right->v[2]) + (left->v[3] * right->v[3]);
  return;
}
