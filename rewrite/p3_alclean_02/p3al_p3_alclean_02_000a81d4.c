/* GT PSP EBOOT 0x000a81d4 - leaf helper */
#include "p3_alclean_02.h"
float p3al_p3_alclean_02_000a81d4(Arg0Object_11101c *object, void *value2)
{
  Frame_000a81d4 frame;
  u32 word;
  LocalView_p3_alclean_02_000a81d4_tmp2 *object_ptr;
  LocalView_p3_alclean_02_000a81d4_fval *item_ptr;
  LocalView_p3_alclean_02_000a81d4_tmp3 *node_ptr;
  u32 offset;
  void *aux_ptr;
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
  float output_f_1;
  float output_f_2;
  float output_f_3;
  item_ptr = ((void *) object) + 0x10;
  if (object->s16_c < 0)
  {
    item_ptr = ((void *) item_ptr) + ((object->s16_c * 4) * 4);
  }
  range_f = object->f32_0;
  gain_f = GenNegF(item_ptr->f32_8);
  amount_f = GenNegF(object->f32_8);
  output_f_2 = item_ptr->f32_0;
  offset = 0;
  aux_ptr = value2 + 0x1c;
  offset_f = GenSubF(output_f_2, range_f);
  limit_f = GenSubF(gain_f, amount_f);
  output_f_3 = 1.0f;
  output_f_1 = GenAddF(GenMulF(offset_f, offset_f), GenMulF(limit_f, limit_f));
  do
  {
    node_ptr = (value2 + 100) + ((offset & 7) * 0x44);
    if (node_ptr->s32_20 == 0)
    {
      word = offset - 1;
      if ((offset & 8) != 0)
      {
        word = offset + 1;
      }
      object_ptr = (value2 + 100) + ((word & 7) * 0x44);
      level_f = GenSubF(node_ptr->f32_1c, amount_f);
      ratio_f = object_ptr->f32_18;
      time_f = GenSubF(node_ptr->f32_18, range_f);
      scale_f = object_ptr->f32_1c;
      rate_f = GenSubF(ratio_f, range_f);
      delta_f = GenSubF(scale_f, amount_f);
      weight_f = GenSubF(node_ptr->f32_18, ratio_f);
      factor_f = GenSubF(node_ptr->f32_1c, scale_f);
      ratio_f = GenSubF(ratio_f, output_f_2);
      scale_f = GenSubF(scale_f, gain_f);
      if (!(0.0f <= GenSubF(GenMulF(offset_f, level_f), GenMulF(limit_f, time_f))) && !(GenSubF(GenMulF(offset_f, delta_f), GenMulF(limit_f, rate_f)) <= 0.0f))
      {
        value_f = 0.0f;
        if (!(GenSubF(GenMulF(delta_f, weight_f), GenMulF(rate_f, factor_f)) < 0.0f) && !(0.0f < GenSubF(GenMulF(weight_f, scale_f), GenMulF(factor_f, ratio_f))))
        {
          output_f = GenAddF(GenMulF(offset_f, time_f), GenMulF(limit_f, level_f));
          if (output_f < 0.0f)
          {
            scale_f = GenAddF(GenMulF(weight_f, weight_f), GenMulF(factor_f, factor_f));
            if (scale_f == 0.0f)
            {
              factor_f = GenMulF(factor_f, 0.0f);
            }
            else
            {
              value_f = GenDivF(GenSubF(GenMulF(weight_f, GenNegF(rate_f)), GenMulF(delta_f, factor_f)), scale_f);
              factor_f = GenMulF(value_f, factor_f);
            }
            frame.slot_54 = GenAddF(delta_f, factor_f);
            frame.slot_58 = GenAddF(rate_f, GenMulF(value_f, weight_f));
          }
          else
          {
            if (!(output_f_1 < output_f))
            {
              factor_f = 1.0f;
              if (output_f_1 != 0.0f)
              {
                output_f = GenDivF(output_f, output_f_1);
                factor_f = GenDivF(output_f_3, GenSqrtF(output_f_1));
              }
              frame.slot_60 = GenSubF(GenMulF(output_f, offset_f), time_f);
              frame.slot_5c = GenSubF(GenMulF(output_f, limit_f), level_f);
              scale_f = (float) FUN_00346708(&frame.slot_60);
              if (0.25f < scale_f)
              {
                frame.slot_60 = GenNegF(output_f);
                if (((s32) offset) < 8)
                {
                  frame.slot_60 = GenSubF(output_f_3, output_f);
                }
                frame.slot_5c = GenMulF(limit_f, frame.slot_60);
                frame.slot_60 = GenMulF(offset_f, frame.slot_60);
                FUN_00346c0c(aux_ptr, aux_ptr, &frame.slot_60);
                FUN_000a7798(value2, value2 + 0x18, 0);
              }
              else
              {
                FUN_00346c0c(aux_ptr, aux_ptr, &frame.slot_60);
                FUN_000a7798(value2, value2 + 0x18, 0);
                node_ptr->f32_30 = GenMulF(limit_f, factor_f);
                node_ptr->u32_20 = node_ptr->u32_20 | 1;
                node_ptr->f32_2c = GenMulF(offset_f, factor_f);
                GT_STORE_P(node_ptr->ptr_34 , object);
              }
              goto label_1;
            }
            delta_f = GenAddF(GenMulF(weight_f, weight_f), GenMulF(factor_f, factor_f));
            frame.slot_54 = GenMulF(factor_f, 0.0f);
            if (delta_f != 0.0f)
            {
              value_f = GenDivF(GenSubF(GenMulF(weight_f, GenNegF(ratio_f)), GenMulF(factor_f, scale_f)), delta_f);
              frame.slot_54 = GenMulF(value_f, factor_f);
            }
            frame.slot_54 = GenAddF(scale_f, frame.slot_54);
            frame.slot_58 = GenAddF(ratio_f, GenMulF(value_f, weight_f));
          }
          FUN_00346c30(aux_ptr, aux_ptr, &frame.slot_58);
          FUN_000a7798(value2, value2 + 0x18, 0);
        }
      }
    }
    label_1:
    offset = offset + 1;

    if (0xf < ((s32) offset))
    {
      return 0.0f;
    }
  }
  while (1);
}
