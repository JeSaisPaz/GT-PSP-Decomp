/* GT PSP EBOOT 0x00346744 - squared length of a 4-vector */
#include "r7_geom.h"

float geom_vec4_len_sq_00346744(GtVec4 * v)
{
  return ((((v->x) * (v->x)) + (v->y * v->y)) + (v->z * v->z)) + (v->w * v->w);
}
