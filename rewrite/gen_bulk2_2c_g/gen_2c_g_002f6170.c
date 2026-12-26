/* GT PSP EBOOT 0x002f6170 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f6170(u32 value, s32 value2, u32 value3, u32 value4)
{
  if (value2 < 0)
  {
    gen_callee_002f60f0(gt_ptr_from_u32(value), value3, value4);
    return;
  }
  gen_callee3_002f4904(value, value3, value4);
  gen_callee3_002f5e88(value, value2, value3, value4);
  gen_callee_002f4434(value);
  return;
}
