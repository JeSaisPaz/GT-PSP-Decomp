/* GT PSP EBOOT 0x00346c9c - two dot products against a 4-vector pair */
#include "r7_geom.h"

void geom_vec4_dot_pair_00346c9c(GtVec2 * out, GtVec4 * a, GtVec4 * b)
{
  out->x = ((a->x) * (b->x)) + (a->z * b->y);
  out->y = (a->y * (b->x)) + (a->w * b->y);
  return;
}
