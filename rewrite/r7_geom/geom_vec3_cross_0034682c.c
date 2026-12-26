/* GT PSP EBOOT 0x0034682c - cross product of two 3-vectors */
#include "r7_geom.h"

void geom_vec3_cross_0034682c(GtVec3 * out, GtVec3 * a, GtVec3 * b)
{
  out->x = (a->y * b->z) - (a->z * b->y);
  out->y = (a->z * (b->x)) - ((a->x) * b->z);
  out->z = ((a->x) * b->y) - (a->y * (b->x));
  return;
}
