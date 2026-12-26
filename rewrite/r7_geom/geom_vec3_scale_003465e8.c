/* GT PSP EBOOT 0x003465e8 - scale a 3-vector */
#include "r7_geom.h"

void geom_vec3_scale_003465e8(float scale, GtVec3 * v)
{
  v->x = (v->x) * scale;
  v->z = scale * v->z;
  v->y = scale * v->y;
  return;
}
