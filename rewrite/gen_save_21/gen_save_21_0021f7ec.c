/* GT PSP EBOOT 0x0021f7ec - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021f7ec(GenObj_save_21_arg0_1773ad *value, u32 value2)
{
  u32 result;
  gen_callee_eaddcc_0021f7a8(value);
  result = gen_callee_79f2f4_00331840(0x80, value2);
  value->f_6c = result;
  gen_callee_b1984c_002b5144(value, result, value2);
  return;
}
