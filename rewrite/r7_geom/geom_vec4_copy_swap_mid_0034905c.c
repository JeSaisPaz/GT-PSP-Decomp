/* GT PSP EBOOT 0x0034905c - copy 4-vector swapping middle lanes */
#include "r7_geom.h"

void geom_vec4_copy_swap_mid_0034905c(GtVec4 * dst, GtVec4 * src)
{
  dst->x = src->x;
  dst->z = src->y;
  dst->y = src->z;
  dst->w = src->w;
  return;
}
