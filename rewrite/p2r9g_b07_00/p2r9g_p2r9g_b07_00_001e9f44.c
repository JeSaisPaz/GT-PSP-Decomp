/* GT PSP EBOOT 0x001e9f44 - leaf helper */
#include "p2r9g_b07_00.h"
float p2r9g_p2r9g_b07_00_001e9f44(Arg0Object_9d8cd9 *value)
{
  float *items;
  s32 count;
  s32 have;
  s32 i;
  float sum_f;
  float avg_f;
  float first_f;
  float scale_f;
  float ratio_f;
  float value_f;
  items = &value->f32_a6c;
  count = value->s32_264;
  have = count - 1;
  sum_f = 0.0f;
  if (0 < have)
  {
    i = 0;
    do
    {
      sum_f = GenAddF(sum_f, items[i]);
      i = i + 1;
    } while (have != i);
  }
  avg_f = GenMulF(GenDivF(sum_f, (float) count), GenSubF(value->f32_258, 1.0f));
  if (have < 1)
  {
    return 1.0f;
  }
  first_f = items[0];
  scale_f = 1.0f;
  ratio_f = GenAddF(first_f, 0.0f);
  value_f = first_f;
  i = 0;
  if (avg_f < ratio_f)
  {
    scale_f = 1.0f;
    ratio_f = 0.0f;
  }
  else
  {
    while (1)
    {
      i = i + 1;
      scale_f = GenAddF(scale_f, 1.0f);
      if (have == i)
      {
        return scale_f;
      }
      value_f = items[i];
      if (avg_f < GenAddF(value_f, ratio_f))
      {
        break;
      }
      ratio_f = GenAddF(value_f, ratio_f);
    }
  }
  return GenAddF(scale_f, GenDivF(GenSubF(avg_f, ratio_f), value_f));
}
