/* GT PSP EBOOT 0x0037ee54 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037ee54(u32 value, u32 value2)
{
  u32 result;
  result = 0x80440010;
  if (value < 4)
  {
    result = 0x80440011;
    if ((value2 - 0x40) < 0xff81)
    {
      result = 0x80440011;
      if ((value2 & 0x3f) == 0)
      {
        result = gen_callee_00476bd8(((u32 *) gen_arru8_005700ec)[value], value2);
      }
    }
  }
  return result;
}
