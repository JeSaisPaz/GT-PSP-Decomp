/* GT PSP EBOOT 0x002f5df0 - leaf helper */
#include "gen_bulk2_2c_g.h"

u64 gen_2c_g_002f5df0(GenObj_2c_g_arg0_e281fe *value, u32 value2)
{
  GenFrame_002f5df0 frame;
  frame.f_30[0] = value2;
  return gen_callee_0043e424(GT_LOAD_P(void, value->f_34), GT_LOAD_P(void, value->f_34) + (((u32) value->f_12) * 8), frame.f_30);
}
