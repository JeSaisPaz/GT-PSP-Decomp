/* GT PSP EBOOT 0x00346bec - scalar cross product of 2-vectors */
#include "r7_geom.h"

float geom_vec2_cross_00346bec(GtVec2 * a, GtVec2 * b)
{
  return ((a->x) * b->y) - (a->y * (b->x));
}
