/* GT PSP EBOOT 0x00317f1c - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00317f1c(GenObj_2c_m_arg0_1db263 *value, s32 value2)
{
  u32 result;
  if (value2 != 0)
  {
    result = gen_callee_00317e60(value, value2);
    value->f_8 = result;
  }
  return;
}
