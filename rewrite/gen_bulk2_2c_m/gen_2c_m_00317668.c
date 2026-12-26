/* GT PSP EBOOT 0x00317668 - leaf helper */
#include "gen_bulk2_2c_m.h"

s64 gen_2c_m_00317668(s32 value)
{
  u32 result;
  u32 result2;
  result = gen_callee_0031740c(gt_ptr_from_u32(value));
  result2 = gen_callee_0031760c(value + 4);
  return gen_callee_00317620(result, result2);
}
