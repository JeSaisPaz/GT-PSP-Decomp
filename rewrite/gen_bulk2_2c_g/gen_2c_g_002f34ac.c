/* GT PSP EBOOT 0x002f34ac - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f34ac(GenObj_2c_g_arg0_459734 *value, u8 value2)
{
  GenFrame_002f34ac frame;
  GT_STORE_P(frame.f_50 , gen_code_002f3374);
  frame.f_34 = 0;
  GT_STORE_P(frame.f_38 , gen_code_002f3374);
  frame.f_4c = 0;
  frame.f_48 = value2;
  frame.f_30 = value2;
  gen_callee_0043c088(frame.f_20, value->f_1c, value->f_1c + (((u32) value->f_16) * 0x20), &frame.f_50);
  return;
}
