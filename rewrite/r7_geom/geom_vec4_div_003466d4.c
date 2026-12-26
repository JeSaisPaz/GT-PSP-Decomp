/* GT PSP EBOOT 0x003466d4 - divide a 4-vector */
#include "r7_geom.h"

void geom_vec4_div_003466d4(float divisor, GtVec4 * v)
{
  v->x = (v->x) / divisor;
  v->w = v->w / divisor;
  v->y = v->y / divisor;
  v->z = v->z / divisor;
  return;
}
