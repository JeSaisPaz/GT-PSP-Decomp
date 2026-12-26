/* GT PSP EBOOT 0x002ddee4 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002ddee4(s32 value, s32 value2)
{
  u8 word;
  u8 word2;
  word = value < (-0x1000);
  if (0x1000 < value)
  {
    value = 0x1000;
  }
  word2 = value2 < (-0x1000);
  if (word)
  {
    value = -0x1000;
  }
  if (0x1000 < value2)
  {
    value2 = 0x1000;
  }
  if (word2)
  {
    value2 = -0x1000;
  }
  if ((gen_data_0053c6a0 != ((u32) value)) || (gen_data_0053c6a4 != ((u32) value2)))
  {
    gen_data_0053c6a0 = value;
    gen_data_0053c6a4 = value2;
    gen_callee_002de088(0);
  }
  return;
}
