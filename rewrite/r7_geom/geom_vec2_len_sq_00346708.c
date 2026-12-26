/* GT PSP EBOOT 0x00346708 - squared length of a 2-vector */
#include "r7_geom.h"

float geom_vec2_len_sq_00346708(GtVec2 * v)
{
  return ((v->x) * (v->x)) + (v->y * v->y);
}
