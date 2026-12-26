/* GT PSP EBOOT 0x000ff45c - leaf helper */
#include "p2_b03_01.h"
s32 gen_p2_b03_01_000ff45c(float fvalue, Arg1Object_37b424 *value2)
{
  s32 offset;
  s32 word;
  u32 delta;
  u32 distance;
  float value_f;
  float scale_f;
  scale_f = GT_LOAD_P(LocalView_p2_b03_01_NestedView_000ff45c_1, value2->ptr_60)->f32_24;
  fvalue = GenSubF(fvalue, scale_f);
  distance = (u32) value2->u16_3c;
  if (fvalue < 0.0f)
  {
    fvalue = GenAddF(fvalue, value2->f32_14);
  }
  offset = 0;
  if (1 < distance)
  {
    offset = 1;
    word = distance + 1;
    do
    {
      delta = word / 2;
      value_f = GenSubF(*((float *) ((((u8 *) GT_LOAD_P(LocalView_p2_b03_01_NestedView_000ff45c_1, value2->ptr_60)) + ((delta * 0x28))) + 0x24)), scale_f);
      if (value_f < 0.0f)
      {
        value_f = GenAddF(value_f, value2->f32_14);
      }
      if (value_f < fvalue)
      {
        offset = delta + 1;
        delta = distance;
      }
      word = delta + offset;
      distance = delta;
    }
    while (offset < ((s32) delta));
    offset = offset + (-1);
  }
  return offset;
}
