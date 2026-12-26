/* GT PSP EBOOT 0x002f35dc - leaf helper */
#include "gen_bulk2_2c_g.h"

u64 gen_2c_g_002f35dc(GenObj_2c_g_arg0_459734 *value)
{
  GenFrame_002f35dc frame;
  GT_STORE_P(frame.f_30 , gen_code_002f3290);
  frame.f_2c = 0;
  return gen_callee_0043bf20(value->f_1c, value->f_1c + (((u32) value->f_16) * 0x20), &frame.f_30);
}
