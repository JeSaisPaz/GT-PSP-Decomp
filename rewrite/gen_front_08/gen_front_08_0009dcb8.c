/* GT PSP EBOOT 0x0009dcb8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009dcb8(GenObj_front_08_arg0_59e587 *value, s32 value2, GenObj_front_08_arg2_1898ec *value3)
{
  u32 result;
  if (value3->f_1 != (-1))
  {
    result = gen_callee_599ce2_00128778(value->f_60 + (value2 * 0x14), (s32) value3->f_1);
    gen_callee_1b6d44_00149cf8(value->f_54, value2, 0, result);
  }
  if (value3->f_2 == (-1))
  {
    return;
  }
  result = gen_callee_2e0845_00128790(value->f_60 + (value2 * 0x14), (s32) value3->f_2);
  gen_callee_1b6d44_00149cf8(value->f_54, value2, 1, result);
  return;
}
