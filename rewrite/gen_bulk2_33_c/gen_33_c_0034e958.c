/* GT PSP EBOOT 0x0034e958 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034e958(GenObj_33_c_arg0_06b6a2 *value)
{
  s32 result;
  s32 offset;
  s32 offset2;
  s32 result2;
  offset2 = value->f_14;
  offset = value->f_10;
  result2 = value->f_1c - offset2;
  result = value->f_18 - offset;
  gen_callee_00354a54(offset, offset2, result, result2);
  gen_callee_00354978(offset, offset2, result, result2);
  return;
}
