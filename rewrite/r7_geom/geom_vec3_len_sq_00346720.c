/* GT PSP EBOOT 0x00346720 - squared length of a 3-vector */
#include "r7_geom.h"

float geom_vec3_len_sq_00346720(GtVec3 * v)
{
  return (((v->x) * (v->x)) + (v->y * v->y)) + (v->z * v->z);
}
