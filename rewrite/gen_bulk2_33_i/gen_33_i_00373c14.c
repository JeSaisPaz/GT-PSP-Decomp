/* GT PSP EBOOT 0x00373c14 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_00373c14(u32 value, s32 value2, u32 value3, s32 value4, GenFp_00373c14_object5 object5)
{
  s32 result;
  s32 state;
  u32 offset;
  u32 offset2;
  if (((value3 != 0) && (value4 != 0)) && ((offset = 0, value3 != 0)))
  {
    offset2 = value3;
    do
    {
      value3 = value3 >> 1;
      result = value2 + (value4 * value3);
      state = (*object5)(value, result);
      if (state < 0)
      {
        offset2 = value3;
      }
      else
      {
        offset = value3 + 1;
        if (state < 1)
        {
          return result;
        }
      }
      value3 = offset + offset2;
    }
    while (offset < offset2);
  }
  return 0;
}
