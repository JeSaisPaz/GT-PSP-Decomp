/* GT PSP EBOOT 0x0001bb90 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_0001bb90(u32 value, s32 value2, u32 value3, s32 value4, GenFp_0001bb90_object5 object5)
{
  s32 result;
  s32 state;
  u32 offset;
  while (1)
  {
    offset = value3 >> 1;
    if (offset == 0)
    {
      return value2;
    }
    result = value2 + (offset * value4);
    state = (*object5)(value, result);
    if (state == 0)
      break;
    if (state < 0)
    {
      value3 = offset;
    }
    else
    {
      value3 = value3 - offset;
      value2 = result;
    }
  }

  return result;
}
