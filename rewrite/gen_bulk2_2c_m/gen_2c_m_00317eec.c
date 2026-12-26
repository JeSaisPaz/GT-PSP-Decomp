/* GT PSP EBOOT 0x00317eec - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00317eec(GenObj_2c_m_arg0_5f5451 *value, s32 value2)
{
  u32 result;
  if (value2 != 0)
  {
    result = gen_callee_00317e50(value, gt_ptr_from_u32(value2));
    value->f_4 = result;
  }
  return;
}
