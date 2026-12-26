/* GT PSP EBOOT 0x0041a01c - leaf helper */
#include "gen_bulk2_3d_t.h"

void *gen_3d_t_0041a01c(void *value, u32 value2)
{
  GenFrame_0041a01c frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
