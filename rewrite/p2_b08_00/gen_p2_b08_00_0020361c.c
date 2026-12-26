/* GT PSP EBOOT 0x0020361c - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020361c(Arg0Object_a6520c *value)
{
  u32 word;
  s32 data_word;
  data_word = 1;
  if ((value->f32_16c == 1.0f) && (value->f32_18c == 1.0f))
  {
    word = value->u32_1a0;
  }
  else
  {
    data_word = 0;
    word = value->u32_1a0;
  }
  value->u32_1a0 = (word & 0xffffffef) | (data_word << 4);
  return;
}
