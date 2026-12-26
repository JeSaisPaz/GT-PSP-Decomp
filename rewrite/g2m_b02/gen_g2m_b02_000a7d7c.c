/* GT PSP EBOOT 0x000a7d7c - leaf helper */
#include "g2m_b02.h"
void gen_g2m_b02_000a7d7c(Arg0Object_f04e9a *object, u8 *value2)
{
  u8 word;
  LocalView_g2m_b02_000a7d7c_fval *object_ptr;
  LocalView_g2m_b02_000a7d7c_tmp *item_ptr;
  LocalView_g2m_b02_000a7d7c_tmp2 *node_ptr;
  u32 offset;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  float offset_f;
  float limit_f;
  float range_f;
  float amount_f;
  float gain_f;
  float output_f;
  object_ptr = ((void *) object) + 0x10;
  if (object->s16_c < 0)
  {
    object_ptr = ((void *) object_ptr) + ((object->s16_c * 4) * 4);
  }
  value_f = object_ptr->f32_8;
  range_f = object_ptr->f32_0;
  gain_f = GenNegF(object->f32_8);
  output_f = object->f32_0;
  offset = 8;
  level_f = GenSubF(range_f, output_f);
  delta_f = GenSubF(GenNegF(value_f), gain_f);
  object_ptr = (void *) (value2 + 0x94);
  limit_f = GenSqrtF(GenAddF(GenMulF(level_f, level_f), GenMulF(delta_f, delta_f)));
  do
  {
    if (((u32 *) object_ptr)[-4] == 0)
    {
      ratio_f = GenSubF(GenMulF(level_f, GenSubF(((float *) object_ptr)[-5], gain_f)), GenMulF(delta_f, GenSubF(((float *) object_ptr)[-6], output_f)));
      if (ratio_f < 0.0f)
      {
        factor_f = GenBitsF32((u32) ((u32 *) object_ptr)[-8]);
        time_f = GenBitsF32((u32) ((u32 *) object_ptr)[-7]);
        rate_f = GenSubF(GenMulF(level_f, GenSubF(time_f, gain_f)), GenMulF(delta_f, GenSubF(factor_f, output_f)));
        amount_f = GenSubF(((float *) object_ptr)[-6], factor_f);
        if (0.0f < rate_f)
        {
          scale_f = GenSubF(((float *) object_ptr)[-5], time_f);
          if ((0.0f <= GenSubF(GenMulF(GenSubF(time_f, gain_f), amount_f), GenMulF(GenSubF(factor_f, output_f), scale_f))) && (GenSubF(GenMulF(amount_f, GenSubF(time_f, GenNegF(value_f))), GenMulF(scale_f, GenSubF(factor_f, range_f))) <= 0.0f))
          {
            ratio_f = GenSubF(rate_f, ratio_f);
            factor_f = 1.0f;
            if (ratio_f != 0.0f)
            {
              factor_f = GenDivF(rate_f, ratio_f);
            }
            if (factor_f < ((float *) object_ptr)[-2])
            {
              ((float *) object_ptr)[-2] = factor_f;
              *((u8 *) (((void *) object_ptr) + (-12))) = 1;
              object_ptr->f32_4 = gt_fpu_from_bits((u32) (__UINTPTR_TYPE__) object);
              if (limit_f == 0.0f)
              {
                object_ptr->f32_0 = 0.0f;
                ((float *) object_ptr)[-1] = 1.0f;
              }
              else
              {
                ((float *) object_ptr)[-1] = GenDivF(level_f, limit_f);
                object_ptr->f32_0 = GenDivF(delta_f, limit_f);
              }
            }
          }
        }
      }
    }
    offset = offset - 1;
    object_ptr = ((void *) object_ptr) + 0x44;
  }
  while (offset != 0);
  if ((object->u16_e & 1) != 0)
  {
    offset = 7;
    item_ptr = (void *) (value2 + 0x240);
    node_ptr = (void *) (value2 + 100);
    while (1)
    {
      delta_f = item_ptr->f32_18;
      level_f = item_ptr->f32_1c;
      value_f = GenSubF(GenMulF(GenSubF(node_ptr->f32_18, delta_f), GenSubF(gain_f, level_f)), GenMulF(GenSubF(node_ptr->f32_1c, level_f), GenSubF(output_f, delta_f)));
      if (0.0f < value_f)
      {
        limit_f = item_ptr->f32_14;
        ratio_f = item_ptr->f32_10;
        factor_f = node_ptr->f32_10;
        range_f = node_ptr->f32_14;
        time_f = GenSubF(factor_f, ratio_f);
        rate_f = GenSubF(range_f, limit_f);
        amount_f = GenSubF(GenMulF(time_f, GenSubF(gain_f, limit_f)), GenMulF(rate_f, GenSubF(output_f, ratio_f)));
        if (amount_f < 0.0f)
        {
          offset_f = GenSubF(node_ptr->f32_18, factor_f);
          weight_f = GenSubF(node_ptr->f32_1c, range_f);
          scale_f = GenSubF(GenMulF(GenSubF(gain_f, limit_f), GenSubF(delta_f, ratio_f)), GenMulF(GenSubF(output_f, ratio_f), GenSubF(level_f, limit_f)));
          range_f = GenSubF(GenMulF(offset_f, GenSubF(gain_f, range_f)), GenMulF(weight_f, GenSubF(output_f, factor_f)));
          if ((((0.0f <= GenSubF(GenMulF(rate_f, GenSubF(delta_f, ratio_f)), GenMulF(time_f, GenSubF(level_f, limit_f)))) || ((scale_f <= 0.0f) && (range_f <= 0.0f))) && ((0.0f <= GenSubF(GenMulF(rate_f, offset_f), GenMulF(time_f, weight_f))) || ((word = 0.0f <= scale_f, scale_f = range_f, word)))) && ((0.0f <= scale_f) && (range_f <= 0.0f)))
          {
            value_f = GenSubF(amount_f, value_f);
            delta_f = 1.0f;
            if (value_f != 0.0f)
            {
              delta_f = GenDivF(amount_f, value_f);
            }
            item_ptr = (void *) (((offset & 7) * 0x28) + value2);
            if (delta_f < item_ptr->f32_2a4)
            {
              item_ptr->f32_2a4 = delta_f;
              GT_STORE_P(item_ptr->ptr_2a8 , (void *) object);
              item_ptr->u8_2a1 = 1;
            }
          }
        }
      }
      offset = offset + 1;
      if (offset == 0xf)
        break;
      item_ptr = (void *) node_ptr;
      node_ptr = ((void *) node_ptr) + 0x44;
    }

  }
  return;
}
