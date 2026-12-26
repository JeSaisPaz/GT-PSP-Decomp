/* GT PSP EBOOT 0x00346918 - multiply two 4-vectors */
#include "r7_geom.h"

void geom_vec4_mul_00346918(GtVec4 * out, GtVec4 * a, GtVec4 * b)
{
  out->x = (a->x) * (b->x);
  out->y = a->y * b->y;
  out->z = a->z * b->z;
  out->w = a->w * b->w;
  return;
}
