/* GT PSP EBOOT 0x00346c54 - multiply two 2-vectors */
#include "r7_geom.h"

void geom_vec2_mul_00346c54(GtVec2 * out, GtVec2 * a, GtVec2 * b)
{
  out->x = (a->x) * (b->x);
  out->y = a->y * b->y;
  return;
}
