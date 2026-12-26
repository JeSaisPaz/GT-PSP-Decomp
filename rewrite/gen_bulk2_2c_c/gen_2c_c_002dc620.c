/* GT PSP EBOOT 0x002dc620 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dc620(float fvalue, u32 value2)
{
  s32 offset;
  float fvalue2;
  offset = gen_callee2_002d9cd4(value2, gen_str_0048d16c);
  if (offset != 0)
  {
    if ((gen_data_004b209c <= fvalue) || ((fvalue2 = gen_data_004b20a0, (gen_data_004b20a0 <= fvalue) && ((fvalue2 = fvalue, gen_data_004b209c <= fvalue)))))
    {
      fvalue2 = gen_data_004b209c;
    }
    gen_callee3_002d4cb0(offset + 0x3c, 7, (s32) (fvalue2 * gen_data_004b20a4));
  }
  return;
}
