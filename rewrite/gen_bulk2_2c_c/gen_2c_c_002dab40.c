/* GT PSP EBOOT 0x002dab40 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002dab40(s32 value)
{
  u8 *handle;
  if (gen_data_0053c928 != ((u32) value))
  {
    handle = gen_arru8_0048d034;
    gen_data_0053c928 = value;
    if ((gen_data_004dbb3c & 4) != 0)
    {
      if (value == 0)
      {
        handle = gen_arru8_0048d048;
      }
      gen_callee_002d4464(gen_str_0048d038, handle, value);
    }
  }
  return;
}
