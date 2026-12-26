/* GT PSP EBOOT 0x003ebe64 - leaf helper */
#include "gen_bulk2_3d_i.h"

u32 gen_3d_i_003ebe64(u32 value, GenObj_3d_i_arg1_9d3597 *value2)
{
  GenFrame_003ebe64 frame;
  gen_callee_0016018c(frame.f_30, value2);
  frame.f_20 = value2->f_10;
  gen_callee_002004d4(value, frame.f_30);
  return value;
}
