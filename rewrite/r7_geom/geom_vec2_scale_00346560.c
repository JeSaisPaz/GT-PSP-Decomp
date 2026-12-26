/* GT PSP EBOOT 0x00346560 - scale a 2-vector */
#include "r7_geom.h"

void geom_vec2_scale_00346560(float scale, GtVec2 * v)
{
  v->x = (v->x) * scale;
  v->y = scale * v->y;
  return;
}
