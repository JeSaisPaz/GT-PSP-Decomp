/* GT PSP EBOOT 0x00346a68 - subtract two 3-vectors */
#include "r7_geom.h"

void geom_vec3_sub_00346a68(GtVec3 * out, GtVec3 * a, GtVec3 * b)
{
  out->x = (a->x) - (b->x);
  out->y = a->y - b->y;
  out->z = a->z - b->z;
  return;
}
