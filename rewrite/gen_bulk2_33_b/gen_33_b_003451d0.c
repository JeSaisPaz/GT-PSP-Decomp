/* GT PSP EBOOT 0x003451d0 - leaf helper */
#include "gen_bulk2_33_b.h"

s32 gen_33_b_003451d0(s32 *object, s32 value2, s32 value3)
{
  float fvalue;
  if ((*object) == 0)
  {
    if (value3 == 0)
    {
      return value2;
    }
    fvalue = ((float) value2) * 1.609f;
  }
  else
  {
    if (value3 == 1)
    {
      return value2;
    }
    fvalue = ((float) value2) * 0.62139f;
  }
  return (s32) (fvalue + 0.5f);
}
