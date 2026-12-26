/* GT PSP EBOOT 0x0041662c - leaf helper */
#include "gen_bulk2_3d_s.h"

u32 gen_3d_s_0041662c(GenObj_3d_s_arg0_8c1e43 *value)
{
  u32 result;
  u32 result2;
  result2 = value->f_c;
  result = gen_callee_0035e344(0x14);
  gen_callee_004165ec(0.0f, result, result2);
  return result;
}
