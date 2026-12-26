/* GT PSP EBOOT 0x00092564 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_00092564(u32 value, u32 value2, s32 value3)
{
  s32 offset;
  (void) value;
  (void) value2;
  offset = gen_callee_3696bf_00094230();
  return value3 + offset;
}
