/* GT PSP EBOOT 0x00318218 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00318218(GenObj_2c_m_arg0_9b69ff *value, s32 value2)
{
  u32 result;
  if (value2 != 0)
  {
    result = gen_callee_003181a4(value, value2);
    value->f_8 = result;
    result = gen_callee_00318158(value, value2);
    value->f_c = result;
  }
  return;
}
