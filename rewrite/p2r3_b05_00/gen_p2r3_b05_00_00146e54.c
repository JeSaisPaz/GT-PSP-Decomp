/* GT PSP EBOOT 0x00146e54 - leaf helper */
#include "p2r3_b05_00.h"
void gen_p2r3_b05_00_00146e54(Arg0Object_ea09a6 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  LocalView_p2r3_b05_00_00146e54_tmp *object_ptr;
  LocalView_p2r3_b05_00_00146e54_tmp2 *item_ptr;
  LocalView_p2r3_b05_00_00146e54_tmp3 *node_ptr;
  s32 offset;
  LocalView_p2r3_b05_00_00146e54_tmp5 *record_ptr;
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
  LocalView_p2r3_b05_00_00146e54_tmp5 *result;
  node_ptr = GT_LOAD_P(LocalView_p2r3_b05_00_00146e54_tmp3, value->ptr_8);
  record_ptr = GT_LOAD_P(LocalView_p2r3_b05_00_00146e54_tmp5, value->ptr_c);
  value_f = (float) FUN_0015149c(value);
  if (value2 == '\0')
  {
    gain_f = 0.0f;
    offset = 0;
    output_f_2 = 2.2222223f;
    output_f_1 = 0.0f;
    output_f = 0.0f;
    output_f_3 = 1.5707964f;
    do
    {
      object_ptr = FUN_f2d4_00151300(value, offset);
      item_ptr = FUN_001514a8(value, offset);
      rate_f = item_ptr->f32_10;
      level_f = item_ptr->f32_c;
      scale_f = object_ptr->f32_74;
      factor_f = GenNegF(level_f);
      time_f = object_ptr->f32_7c;
      delta_f = object_ptr->f32_48;
      range_f = GenAddF(GenSubF(GenMulF(scale_f, GenNegF(rate_f)), object_ptr->f32_44), GenMulF(GenNegF(rate_f), time_f));
      amount_f = GenAddF(object_ptr->f32_88, object_ptr->f32_8c);
      limit_f = 0.0f;
      if (object_ptr->f32_58 == output_f)
      {
        label_1:
        ratio_f = GenMulF(limit_f, rate_f);

        label_2:
        weight_f = GenMulF(amount_f, level_f);

      }
      else
      {
        offset_f = object_ptr->f32_34;
        weight_f = GenSubF(object_ptr->f32_30, offset_f);
        if (offset_f < (-1.388889f))
          goto label_1;
        ratio_f = GenMulF(rate_f, 0.0f);
        if (1.388889f < offset_f)
          goto label_2;
        if ((-0.5555556f) <= weight_f)
        {
          if (weight_f <= 0.5555556f)
          {
            weight_f = GenAddF(GenMulF(rate_f, object_ptr->f32_2c), GenMulF(level_f, object_ptr->f32_30));
            ratio_f = GenMulF(rate_f, 0.0f);
            if ((weight_f <= 2.777778f) && ((ratio_f = GenMulF(rate_f, 0.0f), (-2.777778f) <= weight_f)))
            {
              if (0.5555556f < weight_f)
              {
                weight_f = GenMulF(GenAddF(GenDivF(GenSubF(weight_f, 0.5555556f), output_f_2), 1.0f), output_f_3);
              }
              else
                if (weight_f < (-0.5555556f))
              {
                weight_f = GenMulF(GenSubF(GenDivF(GenAddF(weight_f, 0.5555556f), output_f_2), 1.0f), output_f_3);
              }
              else
              {
                weight_f = GenMulF(weight_f, 2.8274333f);
              }
              limit_f = (float) FUN_b510_00345cc8(weight_f);
              weight_f = (float) FUN_003459b8(GenMulF(offset_f, 1.1309733f));
              rate_f = item_ptr->f32_10;
              level_f = item_ptr->f32_c;
              limit_f = GenMulF(GenMulF(limit_f, weight_f), object_ptr->f32_58);
              goto label_1;
            }
            goto label_2;
          }
          weight_f = GenMulF(amount_f, level_f);
        }
        else
        {
          weight_f = GenMulF(amount_f, level_f);
        }
      }
      offset = offset + 1;
      weight_f = GenSubF(GenSubF(range_f, ratio_f), weight_f);
      object_ptr->f32_80 = weight_f;
      gain_f = GenAddF(gain_f, weight_f);
      output_f_1 = GenAddF(output_f_1, GenSubF(GenMulF(GenAddF(GenSubF(GenAddF(GenSubF(GenMulF(scale_f, factor_f), delta_f), GenMulF(factor_f, time_f)), GenMulF(limit_f, level_f)), GenMulF(amount_f, rate_f)), item_ptr->f32_14), GenMulF(weight_f, item_ptr->f32_18)));
    }
    while (offset != 4);
    if (node_ptr->u8_1 < 0x7d)
    {
      scale_f = node_ptr->f32_6f8;
    }
    else
    {
      output_f = node_ptr->f32_698;
      if (0.0f < output_f)
      {
        output_f_2 = GenMulF(node_ptr->f32_6c8, 0.17999999f);
        if (1.0f < output_f_2)
        {
          output_f_2 = 1.0f;
        }
        else
          if (output_f_2 < (-1.0f))
        {
          output_f_2 = -1.0f;
        }
        scale_f = node_ptr->f32_6f8;
        output_f_3 = GenMulF(scale_f, 0.15915494f);
        gain_f = GenAddF(gain_f, GenMulF(GenMulF(output_f_2, output_f), -19600.0f));
        if (1.0f < output_f_3)
        {
          output_f_3 = 1.0f;
        }
        else
          if (output_f_3 < (-1.0f))
        {
          output_f_3 = -1.0f;
        }
        output_f_1 = GenAddF(output_f_1, GenMulF(GenMulF(output_f_3, output_f), -58800.0f));
      }
      else
      {
        scale_f = node_ptr->f32_6f8;
      }
    }
    output_f_1 = GenMulF(output_f_1, record_ptr->f32_14c);
    node_ptr->f32_6e0 = output_f_1;
    scale_f = GenAddF(scale_f, GenMulF(value_f, output_f_1));
    node_ptr->f32_6f8 = scale_f;
    value_f = GenAddF(node_ptr->f32_56c, GenMulF(GenAddF(GenMulF(GenSubF(output_f_1, node_ptr->f32_568), 500.0f), GenMulF(node_ptr->f32_56c, -20.0f)), 0.016683333f));
    node_ptr->f32_56c = value_f;
    node_ptr->f32_568 = GenAddF(node_ptr->f32_568, GenMulF(value_f, 0.016683333f));
    if (6.2831855f < scale_f)
    {
      node_ptr->f32_6f8 = GenBitsF32((u32) 0x40c90fdb);
    }
    else
      if (scale_f < (-6.2831855f))
    {
      node_ptr->f32_6f8 = GenBitsF32((u32) 0xc0c90fdb);
    }
    node_ptr->f32_6b8 = GenDivF(gain_f, node_ptr->f32_5d8);
  }
  else
  {
    node_ptr->f32_6b8 = GenBitsF32((u32) 0);
    node_ptr = 0;
    do
    {
      result = (LocalView_p2r3_b05_00_00146e54_tmp5 *) FUN_f2f9_00151300(value, node_ptr);
      node_ptr = (void *) (&node_ptr->u8_1);
      result->u32_80 = 0;
    }
    while (node_ptr != ((void *) 4));
  }
  return;
}
