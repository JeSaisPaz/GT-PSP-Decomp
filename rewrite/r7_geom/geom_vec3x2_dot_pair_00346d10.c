/* GT PSP EBOOT 0x00346d10 - two dot-plus-row products */
#include "r7_geom.h"

void geom_vec3x2_dot_pair_00346d10(GtVec2 * out, float *src, GtVec2 * b)
{
  out->x = (((*src) * (b->x)) + (src[3] * b->y)) + src[6];
  out->y = ((src[1] * (b->x)) + (src[4] * b->y)) + src[7];
  return;
}
