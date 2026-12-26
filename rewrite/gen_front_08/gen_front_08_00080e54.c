/* GT PSP EBOOT 0x00080e54 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080e54(u32 value, s32 value2)
{
  if (value2 < 0)
  {
    gen_callee_9dc4e6_00080da0(value, 1);
    return;
  }
  gen_callee_9dc4e6_00080da0(value, 0);
  gen_callee_44a1eb_00080df4(value, value2, 1);
  return;
}
