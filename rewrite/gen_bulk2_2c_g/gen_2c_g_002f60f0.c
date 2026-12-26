/* GT PSP EBOOT 0x002f60f0 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f60f0(GenObj_2c_g_arg0_8703b9 *value, u32 value2, u32 value3)
{
  u32 offset;
  gen_callee2_002f4904(value, gt_ptr_from_u32(value2));
  if (value->f_10 != 0)
  {
    offset = 0;
    do
    {
      gen_callee2_002f5e88(value, offset, value2, value3);
      offset = offset + 1;
    }
    while (offset < value->f_10_u16);
  }
  gen_callee2_002f4434(value);
  return;
}
