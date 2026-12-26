/* GT PSP EBOOT 0x00062434 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_06_00062434(s32 *object, u32 value2)
{
  s32 result;
  s32 offset;
  offset = *object;
  if ((offset == 0) || (0x3f < value2))
  {
    offset = 0;
  }
  else
  {
    object[value2 + 1] = value2;
    result = gen_callee_d33984_00062174();
    offset = offset + (value2 * result);
  }
  return offset;
}
