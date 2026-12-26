/* GT PSP EBOOT 0x003f4fc0 - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f4fc0(s32 value, s32 value2, s32 value3)
{
  s32 offset;
  if (value3 <= ((value2 - value) >> 3))
  {
    offset = value;
    do
    {
      value = offset + (value3 * 8);
      gen_callee_003f4ecc(offset, value, value);
      offset = value;
    }
    while (value3 <= ((value2 - value) >> 3));
  }
  gen_callee_003f4ecc(value, value2, value);
  return;
}
