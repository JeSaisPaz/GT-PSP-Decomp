/* GT PSP EBOOT 0x00346bcc - dot product of two 2-vectors */
#include "r7_geom.h"

float geom_vec2_dot_00346bcc(GtVec2 * a, GtVec2 * b)
{
  return ((a->x) * (b->x)) + (a->y * b->y);
}
