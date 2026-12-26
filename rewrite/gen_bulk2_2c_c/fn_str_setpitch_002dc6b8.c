/* GT PSP EBOOT 0x002dc6b8 - leaf helper */
#include "gen_bulk2_2c_c.h"

void fn_str_setpitch_002dc6b8(float fvalue, u32 value2)
{
  s32 offset;
  float fvalue2;
  offset = gen_callee2_002d9cd4(value2, gen_str_0048d174);
  if (offset != 0)
  {
    fvalue2 = 0.0f;
    if ((gen_data_004b20a8 <= fvalue) || ((0.0f <= fvalue) && ((fvalue2 = fvalue, gen_data_004b20a8 <= fvalue))))
    {
      fvalue2 = gen_data_004b20a8;
    }
    gen_callee3_002d4cb0(offset + 0x3c, 9, (s32) (fvalue2 * gen_data_004b20ac));
  }
  return;
}
