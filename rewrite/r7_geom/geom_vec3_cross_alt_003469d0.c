/* GT PSP EBOOT 0x003469d0 - cross product variant */
#include "r7_geom.h"

void geom_vec3_cross_alt_003469d0(GtVec3 * out, GtVec3 * a, GtVec3 * b)
{
  out->x = (a->y * b->z) - (a->z * b->y);
  out->y = (a->z * (b->x)) - ((a->x) * b->z);
  out->z = ((a->x) * b->y) - (a->y * (b->x));
  return;
}
