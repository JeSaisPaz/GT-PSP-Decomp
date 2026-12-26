/* GT PSP EBOOT 0x000ffb30 - leaf helper */
#include "p2r9s_b03_00.h"
u32 p2r9s_p2r9s_b03_00_000ffb30(Arg0Object_6db45e *value, Arg1Object_3d5044 *object2, Arg2Object_c76783 *object3, Arg2Object_c76783 *object4, u32 value5)
{
  Frame_000ffb30 frame;
  LocalView_p2r9s_b03_00_000ffb30_ptr *object_ptr;
  LocalView_p2r9s_b03_00_000ffb30_ptr2 *item_ptr;
  Arg2Object_c76783 *node_ptr;
  Arg2Object_c76783 *record_ptr;
  LocalView_p2r9s_b03_00_000ffb30_fval3 *owner_ptr;
  float *aux_ptr;
  LocalView_p2r9s_b03_00_000ffb30_fval5 *target_ptr;
  float *temp_ptr;
  void *cursor;
  LocalView_p2r9s_b03_00_000ffb30_ptr3 *slot_ptr;
  LocalView_p2r9s_b03_00_000ffb30_fval3 *entry_ptr;
  void *scan_ptr;
  void *call_ptr;
  s32 best;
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
  void *walk_ptr;
  output_f_2 = object3->f32_8;
  item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000ffb30_ptr2, value->ptr_7c)) + (value5 * 0x10));
  output_f = object3->f32_0;
  output_f_1 = object3->f32_4;
  walk_ptr = (void *) ((__INTPTR_TYPE__) ((s32) item_ptr->s16_0));
  output_f_3 = GenSubF(object4->f32_0, output_f);
  output_f_5 = GenSubF(object4->f32_4, output_f_1);
  output_f_6 = GenSubF(object4->f32_8, output_f_2);
  if (0 < item_ptr->s16_0)
  {
    frame.slot_44 = 0.0f;
    scan_ptr = 0;
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000ffb30_ptr3, item_ptr->ptr_8);
    frame.slot_54 = 0.0f;
    best = -1;
    frame.slot_48 = 0.0f;
    frame.slot_4c = 0.0f;
    cursor = (void *) GT_LOAD_P(void, value->voidptr_74);
    frame.slot_58 = 0.0f;
    frame.slot_50 = 0.0f;
    frame.slot_5c = 3.4028235e+38f;
    do
    {
      object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000ffb30_ptr3, value->ptr_78)) + (((u32) slot_ptr->u16_0) * 0xc));
      node_ptr = cursor + (((u32) object_ptr->u16_0) * 0x10);
      record_ptr = cursor + (((u32) object_ptr->u16_2) * 0x10);
      amount_f = node_ptr->f32_8;
      limit_f = node_ptr->f32_0;
      range_f = node_ptr->f32_4;
      weight_f = GenSubF(limit_f, output_f);
      rate_f = GenSubF(range_f, output_f_1);
      time_f = GenSubF(amount_f, output_f_2);
      ratio_f = GenSubF(record_ptr->f32_0, output_f);
      delta_f = GenSubF(record_ptr->f32_4, output_f_1);
      factor_f = GenSubF(record_ptr->f32_8, output_f_2);
      output_f_4 = GenAddF(GenAddF(GenMulF(output_f_3, GenSubF(GenMulF(rate_f, factor_f), GenMulF(time_f, delta_f))), GenMulF(output_f_5, GenSubF(GenMulF(time_f, ratio_f), GenMulF(weight_f, factor_f)))), GenMulF(output_f_6, GenSubF(GenMulF(weight_f, delta_f), GenMulF(rate_f, ratio_f))));
      node_ptr = cursor + (((u32) object_ptr->u16_4) * 0x10);
      if (!(0.0f < output_f_4))
      {
        level_f = GenSubF(node_ptr->f32_8, output_f_2);
        gain_f = GenSubF(node_ptr->f32_0, output_f);
        offset_f = GenSubF(node_ptr->f32_4, output_f_1);
        scale_f = GenAddF(GenAddF(GenMulF(output_f_3, GenSubF(GenMulF(time_f, offset_f), GenMulF(rate_f, level_f))), GenMulF(output_f_5, GenSubF(GenMulF(weight_f, level_f), GenMulF(time_f, gain_f)))), GenMulF(output_f_6, GenSubF(GenMulF(rate_f, gain_f), GenMulF(weight_f, offset_f))));
        if (!(0.0f < scale_f) && ((ratio_f = GenAddF(GenAddF(GenMulF(output_f_3, GenSubF(GenMulF(delta_f, level_f), GenMulF(factor_f, offset_f))), GenMulF(output_f_5, GenSubF(GenMulF(factor_f, gain_f), GenMulF(ratio_f, level_f)))), GenMulF(output_f_6, GenSubF(GenMulF(ratio_f, offset_f), GenMulF(delta_f, gain_f))))), !(0.0f < ratio_f)))
        {
          level_f = GenSubF(node_ptr->f32_0, limit_f);
          offset_f = GenSubF(node_ptr->f32_4, range_f);
          factor_f = GenSubF(node_ptr->f32_8, amount_f);
          limit_f = GenSubF(record_ptr->f32_0, limit_f);
          range_f = GenSubF(record_ptr->f32_4, range_f);
          amount_f = GenSubF(record_ptr->f32_8, amount_f);
          delta_f = GenSubF(GenMulF(amount_f, level_f), GenMulF(limit_f, factor_f));
          factor_f = GenSubF(GenMulF(range_f, factor_f), GenMulF(amount_f, offset_f));
          amount_f = GenSubF(GenMulF(limit_f, offset_f), GenMulF(range_f, level_f));
          limit_f = GenAddF(GenAddF(GenMulF(output_f_3, factor_f), GenMulF(output_f_5, delta_f)), GenMulF(output_f_6, amount_f));
          range_f = 0.0f;
          if (limit_f != 0.0f)
          {
            range_f = GenAddF(GenAddF(GenMulF(weight_f, factor_f), GenMulF(rate_f, delta_f)), GenMulF(time_f, amount_f));
            if ((0.0f < range_f) || (range_f < limit_f))
              goto label_1;
            range_f = GenDivF(range_f, limit_f);
          }
          if (range_f < frame.slot_5c)
          {
            best = (s32) slot_ptr->u16_0;
            frame.slot_5c = range_f;
            frame.slot_58 = amount_f;
            frame.slot_54 = delta_f;
            frame.slot_50 = factor_f;
            frame.slot_4c = scale_f;
            frame.slot_48 = ratio_f;
            frame.slot_44 = output_f_4;
          }
        }
      }
      label_1:
      scan_ptr = scan_ptr + 1;

      slot_ptr = (void *) (&slot_ptr->u16_2);
    }
    while (walk_ptr != scan_ptr);
    if ((-1) < best)
    {
      cursor = 0;
      object2->f32_0 = GenAddF(output_f, GenMulF(output_f_3, frame.slot_5c));
      object2->f32_4 = GenAddF(object3->f32_4, GenMulF(frame.slot_5c, GenSubF(object4->f32_4, object3->f32_4)));
      output_f_1 = object3->f32_8;
      output_f = object4->f32_8;
      object2->u32_34 = value5;
      object2->f32_30 = GenBitsF32((u32) best);
      object2->f32_8 = GenAddF(output_f_1, GenMulF(frame.slot_5c, GenSubF(output_f, output_f_1)));
      walk_ptr = (void *) GT_LOAD_P(void, value->voidptr_74);
      slot_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000ffb30_ptr3, value->ptr_78)) + (best * 0xc));
      target_ptr = walk_ptr + (((u32) slot_ptr->u16_0) * 0x10);
      entry_ptr = walk_ptr + (((u32) slot_ptr->u16_4) * 0x10);
      owner_ptr = walk_ptr + (((u32) slot_ptr->u16_2) * 0x10);
      node_ptr = (void *) entry_ptr;
      record_ptr = (void *) owner_ptr;
      aux_ptr = (void *) target_ptr;
      temp_ptr = (void *) object2;
      do
      {
        output_f_2 = *aux_ptr;
        output_f_1 = record_ptr->f32_0;
        output_f = node_ptr->f32_0;
        if (output_f_2 < output_f_1)
        {
          if (output_f <= output_f_2)
          {
            output_f_2 = output_f;
          }
          output_f_3 = output_f_2;
          if (output_f <= output_f_1)
          {
            output_f = output_f_1;
          }
        }
        else
        {
          if (output_f <= output_f_1)
          {
            output_f_1 = output_f;
          }
          output_f_3 = output_f_1;
          if (output_f <= output_f_2)
          {
            output_f = output_f_2;
          }
        }
        output_f_1 = *temp_ptr;
        if (output_f < (*temp_ptr))
        {
          output_f_1 = output_f;
        }
        if (output_f_3 < output_f_1)
        {
          output_f_3 = output_f_1;
        }
        cursor = cursor + 1;
        *temp_ptr = output_f_3;
        aux_ptr = (float *) (((u8 *) aux_ptr) + 4);
        record_ptr = (void *) (&record_ptr->f32_4);
        temp_ptr = (float *) (((u8 *) temp_ptr) + 4);
        node_ptr = (void *) (&node_ptr->f32_4);
      }
      while (cursor != ((void *) ((__INTPTR_TYPE__) 3)));
      object2->f32_c = GenBitsF32((u32) (((u8) slot_ptr->u16_6) & 0x1f));
      object2->f32_10 = GenBitsF32((u32) slot_ptr->u8_7);
      output_f_1 = GenDivF(1.0f, GenAddF(frame.slot_4c, GenAddF(frame.slot_44, frame.slot_48))); /* the EBOOT's order */
      output_f = GenMulF((float) (*(u8 *) (void *) (((u8 *) target_ptr) + 0xe)), 0.003921569f);
      output_f = GenAddF(output_f, GenMulF(output_f_1, GenAddF(GenMulF(frame.slot_4c, GenSubF(GenMulF((float) (*(u8 *) (void *) (((u8 *) owner_ptr) + 0xe)), 0.003921569f), output_f)), GenMulF(GenSubF(GenMulF((float) (*(u8 *) (void *) (((u8 *) entry_ptr) + 0xe)), 0.003921569f), output_f), frame.slot_44))));
      if (output_f < 0.0f)
      {
        output_f = 0.0f;
      }
      else
        if (!(output_f < 1.0f))
      {
        output_f = 1.0f;
      }
      object2->f32_14 = output_f;
      output_f = GenMulF((float) (target_ptr->u8_f & 0x7f), 0.007874016f);
      output_f = GenAddF(output_f, GenMulF(output_f_1, GenAddF(GenMulF(frame.slot_4c, GenSubF(GenMulF((float) (owner_ptr->u8_f & 0x7f), 0.007874016f), output_f)), GenMulF(GenSubF(GenMulF((float) (entry_ptr->u8_f & 0x7f), 0.007874016f), output_f), frame.slot_44))));
      if (output_f < 0.0f)
      {
        output_f = 0.0f;
      }
      else
        if (!(output_f < 1.0f))
      {
        output_f = 1.0f;
      }
      object2->f32_18 = output_f;
      output_f = GenDivF(1.0f, GenSqrtF(GenAddF(GenAddF(GenMulF(frame.slot_50, frame.slot_50), GenMulF(frame.slot_54, frame.slot_54)), GenMulF(frame.slot_58, frame.slot_58))));
      object2->f32_24 = GenMulF(frame.slot_58, output_f);
      object2->f32_1c = GenMulF(frame.slot_50, output_f);
      object2->f32_20 = GenMulF(frame.slot_54, output_f);
      output_f_1 = target_ptr->f32_0;
      output_f_3 = target_ptr->f32_4;
      output_f_2 = target_ptr->f32_8;
      object2->f32_2c = frame.slot_5c;
      object2->f32_28 = GenNegF(GenAddF(GenAddF(GenMulF(GenMulF(frame.slot_50, output_f), output_f_1), GenMulF(object2->f32_20, output_f_3)), GenMulF(object2->f32_24, output_f_2)));
      return 1;
    }
  }
  return 0;
}
