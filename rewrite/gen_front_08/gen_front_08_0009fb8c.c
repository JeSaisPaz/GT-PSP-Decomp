/* GT PSP EBOOT 0x0009fb8c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fb8c(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  u32 result;
  if (value->f_18 == 0)
  {
    return 0xffffffff;
  }
  result = (u32) gen_callee_a0a5c0_001405d8(value->f_18, value2);
  return result;
}
