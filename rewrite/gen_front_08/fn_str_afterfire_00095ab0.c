/* GT PSP EBOOT 0x00095ab0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_afterfire_00095ab0(GenObj_front_08_arg0_29c488 *value, s32 value2)
{
  u32 result;
  if (value->f_b88 != value2)
  {
    if (value2 != 0)
    {
      result = gen_callee_247f49_002f54cc(value2, gen_str_0049c880);
      value->f_b8c = result;
      result = gen_callee_247f49_002f54cc(value2, gen_str_0049c88c);
      value->f_b90 = result;
    }
    value->f_b88 = value2;
  }
  return;
}
