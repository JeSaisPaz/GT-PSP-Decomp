/* GT PSP EBOOT 0x002dc520 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dc520(float fvalue, u32 value2)
{
  s32 offset;
  float fvalue2;
  offset = gen_callee2_002d9cd4(value2, gen_str_0048d164);
  if (offset != 0)
  {
    if ((gen_data_004b2090 <= fvalue) || ((fvalue2 = gen_data_004b2094, (gen_data_004b2094 <= fvalue) && ((fvalue2 = fvalue, gen_data_004b2090 <= fvalue)))))
    {
      fvalue2 = gen_data_004b2090;
    }
    gen_callee3_002d4cb0(offset + 0x3c, 6, (s32) (fvalue2 * gen_data_004b2098));
  }
  return;
}
