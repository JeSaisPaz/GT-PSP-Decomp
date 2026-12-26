/* GT PSP EBOOT 0x0032e52c - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032e52c(u32 value)
{
  if (gen_u8_0056516c == '\0')
  {
    return;
  }
  gen_callee_0032e4cc(gt_ptr_from_u32(value));
  gen_callee_0032e2a0(value);
  gen_callee_0032ae2c(gen_arrs32_005650fc);
  gen_callee_0032ae2c(gen_arrs32_00565110);
  gen_callee_0032ae2c(gen_arrs32_00565124);
  return;
}
