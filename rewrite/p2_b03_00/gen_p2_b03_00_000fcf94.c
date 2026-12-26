/* GT PSP EBOOT 0x000fcf94 - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000fcf94(float fvalue, Arg1Object_0cea14 *value2)
{
  s32 offset;
  s32 word;
  s32 delta;
  s32 distance;
  float value_f;
  float scale_f;
  scale_f = GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fcf94_1, value2->ptr_58)->f32_24;
  fvalue = GenSubF(fvalue, scale_f);
  distance = value2->s32_54;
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
      value_f = GenSubF(*((float *) ((((u8 *) GT_LOAD_P(LocalView_p2_b03_00_NestedView_000fcf94_1, value2->ptr_58)) + ((delta * 0x28))) + 0x24)), scale_f);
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
    while (offset < delta);
    offset = offset + (-1);
  }
  return offset;
}
