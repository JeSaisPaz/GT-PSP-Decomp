/* GT PSP EBOOT 0x003466a0 - scale a 4-vector */
#include "r7_geom.h"

void geom_vec4_scale_003466a0(float scale, GtVec4 * v)
{
  v->x = (v->x) * scale;
  v->w = scale * v->w;
  v->y = scale * v->y;
  v->z = scale * v->z;
  return;
}
