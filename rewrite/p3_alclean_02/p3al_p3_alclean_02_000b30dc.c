/* GT PSP EBOOT 0x000b30dc - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000b30dc(void *value, s32 value2, s32 value3, Arg3Object_0e669a *object4)
{
  u32 word;
  u32 data_word;
  Arg3Object_0e669a *object_ptr;
  LocalView_p3_alclean_02_000b30dc_tmp3 *item_ptr;
  Arg3Object_0e669a *node_ptr;
  u32 offset;
  u32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  if ((-1) < value2)
  {
    if (value3 == 0)
    {
      FUN_000b2f80(value, value2, object4);
      return;
    }
    item_ptr = (value + 0xa4) + (value2 * 0x48);
    delta = item_ptr->u32_40;
    factor_f = object4->f32_0;
    if (delta == 0)
    {
      delta_f = -3.4028235e+38f;
      weight_f = 3.4028235e+38f;
    }
    else
    {
      offset = 0;
      weight_f = 3.4028235e+38f;
      delta_f = -3.4028235e+38f;
      do
      {
        node_ptr = ((void *) item_ptr) + (offset * 8);
        data_word = 0;
        word = delta;
        if (offset != (delta - 1))
        {
          data_word = offset + 1;
          word = data_word;
        }
        offset = word;
        object_ptr = ((void *) item_ptr) + (data_word * 8);
        scale_f = node_ptr->f32_4;
        ratio_f = node_ptr->f32_0;
        value_f = GenNegF(GenSubF(object_ptr->f32_4, scale_f));
        if (value_f != 0.0f)
        {
          scale_f = GenDivF(GenAddF(GenMulF(value_f, GenSubF(ratio_f, factor_f)), GenMulF(GenSubF(object_ptr->f32_0, ratio_f), GenSubF(scale_f, object4->f32_4))), value_f);
          if (0.0f <= value_f)
          {
            if (scale_f < weight_f)
            {
              weight_f = scale_f;
            }
          }
          else
            if (delta_f < scale_f)
          {
            delta_f = scale_f;
          }
        }
      }
      while (offset < delta);
    }
    if (value3 < 1)
    {
      factor_f = GenSubF(GenAddF(factor_f, delta_f), 0.01f);
    }
    else
    {
      factor_f = GenAddF(GenAddF(weight_f, factor_f), 0.01f);
    }
    object4->f32_0 = factor_f;
  }
  return;
}
