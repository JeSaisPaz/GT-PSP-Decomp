/* GT PSP EBOOT 0x003467ec - dot product of two 4-vectors */
#include "r7_geom.h"

float geom_vec4_dot_003467ec(GtVec4 * a, GtVec4 * b)
{
  return ((((a->x) * (b->x)) + (a->y * b->y)) + (a->z * b->z)) + (a->w * b->w);
}
