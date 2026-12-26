/* GT PSP EBOOT 0x0037ef94 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037ef94(u32 value, u32 value2, u32 value3, void *object4)
{
  u32 result;
  result = 0x80440010;
  if (value < 4)
  {
    result = 0x8044000a;
    if (value2 < 0x8001)
    {
      result = 0x8044000a;
      if (value3 < 0x8001)
      {
        result = gen_callee_00476ba8(((u32 *) gen_arru8_005700ec)[value], value2, value3, object4);
      }
    }
  }
  return result;
}
