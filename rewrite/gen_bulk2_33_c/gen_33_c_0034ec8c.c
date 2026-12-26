/* GT PSP EBOOT 0x0034ec8c - leaf helper */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034ec8c(s32 value, u32 value2)
{
  u32 result;
  result = gen_callee_00350728(gt_ptr_from_u32(value + 0x20));
  gen_callee_00350720(value + 0x20, value2);
  return result;
}
