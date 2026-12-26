/* GT PSP EBOOT 0x00355a24 - leaf helper */
#include "gen_bulk2_33_e.h"

s32 gen_33_e_00355a24(s32 value, s32 value2, s8 value3)
{
  u32 state;
  if (0 < value)
  {
    state = gen_data_00568e20 - value2;
    while (state < (value - ((u32) (value3 == '\0'))))
    {
      gen_callee_00476c18();
      state = gen_data_00568e20 - value2;
    }

  }
  if (value3 == '\0')
  {
    gen_callee_00476c18();
  }
  return gen_data_00568e20;
}
