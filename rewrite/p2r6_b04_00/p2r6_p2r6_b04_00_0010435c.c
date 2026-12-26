/* GT PSP EBOOT 0x0010435c - leaf helper */
#include "p2r6_b04_00.h"
u32 p2r6_p2r6_b04_00_0010435c(float fvalue, float fvalue2, Arg2Object_6473bd *object3, Arg3Object_69e43e *value4, Arg4Object_d0ad12 *object5, float *object6, s32 value7)
{
  LocalView_p2r6_b04_00_0010435c_ptr *object_ptr;
  LocalView_p2r6_b04_00_0010435c_fval *item_ptr;
  LocalView_p2r6_b04_00_0010435c_fval *node_ptr;
  float *aux_ptr;
  LocalView_p2r6_b04_00_0010435c_fval6 *record_ptr;
  float *temp_ptr;
  LocalView_p2r6_b04_00_0010435c_fval6 *owner_ptr;
  void *cursor;
  LocalView_p2r6_b04_00_0010435c_fval6 *target_ptr;
  s32 offset;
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
  float output_f_4;
  float output_f_5;
  float output_f_6;
  float output_f_7;
  float output_f_8;
  float output_f_9;
  if (0 < value7)
  {
    output_f_8 = 0.0f;
    output_f_5 = object5->f32_14;
    output_f_7 = 0.0f;
    output_f_9 = 0.0f;
    cursor = GT_LOAD_P(void, value4->voidptr_80);
    output_f_6 = object5->f32_10;
    range_f = object5->f32_c;
    offset = 0;
    scale_f = GenBitsF32(0xffffffffu);
    weight_f = 3.4028235e+38f;
    do
    {
      object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r6_b04_00_0010435c_ptr, value4->ptr_88)) + ((s32) gt_fpu_bits(*object6) * 0x14));
      item_ptr = cursor + (object_ptr->s32_0 * 0x10);
      node_ptr = cursor + (object_ptr->s32_8 * 0x10);
      rate_f = item_ptr->f32_0;
      level_f = item_ptr->f32_8;
      offset_f = item_ptr->f32_4;
      output_f_3 = GenSubF(node_ptr->f32_8, level_f);
      output_f_1 = GenSubF(node_ptr->f32_0, rate_f);
      output_f_4 = GenSubF(node_ptr->f32_4, offset_f);
      item_ptr = cursor + (object_ptr->s32_4 * 0x10);
      gain_f = GenSubF(GenMulF(output_f_3, output_f_6), GenMulF(output_f_4, output_f_5));
      ratio_f = GenSubF(item_ptr->f32_0, rate_f);
      factor_f = GenSubF(item_ptr->f32_4, offset_f);
      output_f_2 = GenSubF(GenMulF(output_f_1, output_f_5), GenMulF(output_f_3, range_f));
      value_f = GenSubF(item_ptr->f32_8, level_f);
      output_f = GenSubF(GenMulF(output_f_4, range_f), GenMulF(output_f_1, output_f_6));
      rate_f = GenSubF(object5->f32_0, rate_f);
      offset_f = GenSubF(object5->f32_4, offset_f);
      level_f = GenSubF(object5->f32_8, level_f);
      limit_f = GenAddF(GenAddF(GenMulF(ratio_f, gain_f), GenMulF(factor_f, output_f_2)), GenMulF(value_f, output_f));
      delta_f = GenSubF(GenMulF(factor_f, rate_f), GenMulF(ratio_f, offset_f));
      time_f = GenSubF(GenMulF(value_f, offset_f), GenMulF(factor_f, level_f));
      amount_f = GenDivF(1.0f, limit_f);
      factor_f = GenSubF(GenMulF(ratio_f, level_f), GenMulF(value_f, rate_f));
      value_f = scale_f;
      ratio_f = weight_f;
      if (1e-06f < limit_f)
      {
        output_f_7 = GenAddF(GenAddF(GenMulF(gain_f, rate_f), GenMulF(output_f_2, offset_f)), GenMulF(output_f, level_f));
        if ((0.0f <= output_f_7) && (output_f_7 <= limit_f))
        {
          output_f_9 = GenAddF(GenAddF(GenMulF(range_f, time_f), GenMulF(output_f_6, factor_f)), GenMulF(output_f_5, delta_f));
          if ((0.0f <= output_f_9) && (GenAddF(output_f_7, output_f_9) <= limit_f))
            goto label_1;
        }
      }
      else
        if (((limit_f < (-1e-06f)) && ((output_f_7 = GenAddF(GenAddF(GenMulF(gain_f, rate_f), GenMulF(output_f_2, offset_f)), GenMulF(output_f, level_f)), output_f_7 <= 0.0f))) && (limit_f <= output_f_7))
      {
        output_f_9 = GenAddF(GenAddF(GenMulF(range_f, time_f), GenMulF(output_f_6, factor_f)), GenMulF(output_f_5, delta_f));
        if ((0.0f <= output_f_9) && (limit_f <= GenAddF(output_f_7, output_f_9)))
        {
          label_1:
          output_f_9 = GenMulF(output_f_9, amount_f);

          output_f_8 = GenMulF(amount_f, GenAddF(GenAddF(GenMulF(output_f_1, time_f), GenMulF(output_f_4, factor_f)), GenMulF(output_f_3, delta_f)));
          output_f_7 = GenMulF(output_f_7, amount_f);
          if ((GenSubF(fvalue, 1e-06f) <= output_f_8) && ((output_f_8 <= GenAddF(fvalue2, 1e-06f)) && ((value_f = *object6, ratio_f = output_f_8, weight_f <= output_f_8))))
          {
            value_f = scale_f;
            ratio_f = weight_f;
          }
        }
      }
      offset = offset + 1;
      object6 = (float *) (((u8 *) object6) + 4);
      scale_f = value_f;
      weight_f = ratio_f;
    }
    while (value7 != offset);
    if ((-1) < (s32) gt_fpu_bits(value_f))
    {
      object3->f32_30 = value_f;
      offset = 0;
      object3->f32_0 = GenAddF(object5->f32_0, GenMulF(object5->f32_c, output_f_8));
      object3->f32_4 = GenAddF(object5->f32_4, GenMulF(object5->f32_10, output_f_8));
      object3->f32_8 = GenAddF(object5->f32_8, GenMulF(object5->f32_14, output_f_8));
      cursor = GT_LOAD_P(void, value4->voidptr_80);
      object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r6_b04_00_0010435c_ptr, value4->ptr_88)) + ((s32) gt_fpu_bits(value_f) * 0x14));
      owner_ptr = cursor + (object_ptr->s32_0 * 0x10);
      target_ptr = cursor + (object_ptr->s32_8 * 0x10);
      record_ptr = cursor + (object_ptr->s32_4 * 0x10);
      item_ptr = (void *) target_ptr;
      node_ptr = (void *) record_ptr;
      aux_ptr = (void *) owner_ptr;
      temp_ptr = (void *) object3;
      do
      {
        range_f = *aux_ptr;
        weight_f = node_ptr->f32_0;
        scale_f = item_ptr->f32_0;
        if (range_f < weight_f)
        {
          if (scale_f <= range_f)
          {
            range_f = scale_f;
          }
          output_f_5 = range_f;
          if (scale_f <= weight_f)
          {
            scale_f = weight_f;
          }
        }
        else
        {
          if (scale_f <= weight_f)
          {
            weight_f = scale_f;
          }
          output_f_5 = weight_f;
          if (scale_f <= range_f)
          {
            scale_f = range_f;
          }
        }
        weight_f = *temp_ptr;
        if (scale_f < (*temp_ptr))
        {
          weight_f = scale_f;
        }
        if (weight_f <= output_f_5)
        {
          weight_f = output_f_5;
        }
        offset = offset + 1;
        *temp_ptr = weight_f;
        aux_ptr = (float *) (((u8 *) aux_ptr) + 4);
        node_ptr = (void *) (&node_ptr->f32_4);
        temp_ptr = (float *) (((u8 *) temp_ptr) + 4);
        item_ptr = (void *) (&item_ptr->f32_4);
      }
      while (offset != 3);
      object3->f32_c = gt_fpu_from_bits((u32) (object_ptr->u8_c & 0x1f));
      object3->f32_10 = gt_fpu_from_bits((u32) object_ptr->u8_d);
      scale_f = GenMulF((float) (*(u8 *) (void *) (((u8 *) owner_ptr) + 0xe)), 0.003921569f);
      scale_f = GenAddF(GenAddF(scale_f, GenMulF(GenSubF(GenMulF((float) (*(u8 *) (void *) (((u8 *) record_ptr) + 0xe)), 0.003921569f), scale_f), output_f_7)), GenMulF(GenSubF(GenMulF((float) (*(u8 *) (void *) (((u8 *) target_ptr) + 0xe)), 0.003921569f), scale_f), output_f_9));
      if (scale_f < 0.0f)
      {
        scale_f = 0.0f;
      }
      else
        if (1.0f <= scale_f)
      {
        scale_f = 1.0f;
      }
      object3->f32_14 = scale_f;
      scale_f = GenMulF((float) (owner_ptr->u8_f & 0x7f), 0.007874016f);
      scale_f = GenAddF(GenAddF(scale_f, GenMulF(GenSubF(GenMulF((float) (record_ptr->u8_f & 0x7f), 0.007874016f), scale_f), output_f_7)), GenMulF(GenSubF(GenMulF((float) (target_ptr->u8_f & 0x7f), 0.007874016f), scale_f), output_f_9));
      if (scale_f < 0.0f)
      {
        scale_f = 0.0f;
      }
      else
        if (1.0f <= scale_f)
      {
        scale_f = 1.0f;
      }
      object3->f32_18 = scale_f;
      output_f_5 = target_ptr->f32_8;
      weight_f = record_ptr->f32_0;
      scale_f = target_ptr->f32_0;
      value_f = owner_ptr->f32_4;
      output_f_9 = record_ptr->f32_4;
      output_f_7 = owner_ptr->f32_8;
      range_f = record_ptr->f32_8;
      factor_f = target_ptr->f32_4;
      ratio_f = owner_ptr->f32_0;
      output_f_6 = GenAddF(GenAddF(GenMulF(GenSubF(value_f, output_f_9), GenAddF(output_f_7, range_f)), GenMulF(GenSubF(output_f_9, factor_f), GenAddF(range_f, output_f_5))), GenMulF(GenSubF(factor_f, value_f), GenAddF(output_f_7, output_f_5)));
      output_f_5 = GenAddF(GenAddF(GenMulF(GenSubF(output_f_7, range_f), GenAddF(ratio_f, weight_f)), GenMulF(GenSubF(range_f, output_f_5), GenAddF(weight_f, scale_f))), GenMulF(GenSubF(output_f_5, output_f_7), GenAddF(ratio_f, scale_f)));
      range_f = GenAddF(GenAddF(GenMulF(GenSubF(ratio_f, weight_f), GenAddF(value_f, output_f_9)), GenMulF(GenSubF(weight_f, scale_f), GenAddF(output_f_9, factor_f))), GenMulF(GenSubF(scale_f, ratio_f), GenAddF(value_f, factor_f)));
      weight_f = GenSqrtF(GenAddF(GenAddF(GenMulF(output_f_6, output_f_6), GenMulF(output_f_5, output_f_5)), GenMulF(range_f, range_f)));
      object3->f32_1c = GenDivF(output_f_6, weight_f);
      object3->f32_24 = GenDivF(range_f, weight_f);
      object3->f32_20 = GenDivF(output_f_5, weight_f);
      output_f_6 = owner_ptr->f32_0;
      scale_f = owner_ptr->f32_4;
      output_f_7 = owner_ptr->f32_8;
      object3->f32_2c = output_f_8;
      object3->f32_28 = GenNegF(GenAddF(GenAddF(GenMulF(object3->f32_1c, output_f_6), GenMulF(GenDivF(output_f_5, weight_f), scale_f)), GenMulF(GenDivF(range_f, weight_f), output_f_7)));
      return 1;
    }
  }
  return 0;
}
