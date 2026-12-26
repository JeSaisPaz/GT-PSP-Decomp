/* GT PSP EBOOT 0x00346610 - divide a 3-vector */
#include "r7_geom.h"

void geom_vec3_div_00346610(float divisor, GtVec3 * v)
{
  v->x = (v->x) / divisor;
  v->z = v->z / divisor;
  v->y = v->y / divisor;
  return;
}
