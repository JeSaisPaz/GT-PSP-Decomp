/* GT PSP EBOOT 0x00346c0c - add two 2-vectors */
#include "r7_geom.h"

void geom_vec2_add_00346c0c(GtVec2 * out, GtVec2 * a, GtVec2 * b)
{
  out->x = (a->x) + (b->x);
  out->y = a->y + b->y;
  return;
}
