/* GT PSP EBOOT 0x00416760 - leaf helper */
#include "gen_bulk2_3d_s.h"

u32 gen_3d_s_00416760(GenObj_3d_s_arg0_d01e8c *value)
{
  u32 result;
  u32 result2;
  result2 = value->f_c;
  result = gen_callee_0035e344(0x14);
  gen_callee2_004165ec(value->f_18, result, result2);
  return result;
}
