/* GT PSP EBOOT 0x0031d484 - leaf helper */
#include "gen_bulk2_2c_o.h"

u32 gen_2c_o_0031d484(u32 value, s32 value2)
{
  u32 result;
  s32 result2;
  result = gen_callee_0031d458(gt_ptr_from_u32(value), value2 * 2);
  result2 = gen_callee_0031d458(gt_ptr_from_u32(value), (value2 * 2) + 1);
  return result | (result2 << 8);
}
