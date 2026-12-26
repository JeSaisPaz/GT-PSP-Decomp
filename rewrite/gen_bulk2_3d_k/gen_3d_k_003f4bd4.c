/* GT PSP EBOOT 0x003f4bd4 - leaf helper */
#include "gen_bulk2_3d_k.h"

s32 gen_3d_k_003f4bd4(s32 value, s32 value2)
{
  s32 state;
  if (value2 != 0)
  {
    while (state = GenSrem(value, value2), state != 0)
    {
      value = value2;
      value2 = state;
    }

  }
  return value;
}
