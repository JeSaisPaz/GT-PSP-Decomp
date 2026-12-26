/* GT PSP EBOOT 0x003469a0 - dot product of two 3-vectors */
#include "r7_geom.h"

float geom_vec3_dot_003469a0(GtVec3 * a, GtVec3 * b)
{
  return (((a->x) * (b->x)) + (a->y * b->y)) + (a->z * b->z);
}
