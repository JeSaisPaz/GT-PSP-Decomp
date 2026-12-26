/* GT PSP EBOOT 0x0024a6f4 - leaf helper */
#include "p2r9g_b09_00.h"
void p2r9g_p2r9g_b09_00_0024a6f4(Arg0Object_8fe30a *object, s8 value2, s8 value3)
{
  Frame_0024a6f4 frame;
  LocalView_p2r9g_b09_00_0024a6f4_tmp *object_ptr;
  LocalView_p2r9g_b09_00_0024a6f4_entry *entry;
  void *ptr_a4;
  void *ctx_ptr;
  void *table;
  float level_f;
  float time_f;
  float offset_f;
  float rate_f;
  float limit_f;
  float value_f;
  float range_f;
  float amount_f;
  float scale_f;
  float factor_f;
  float weight_f;
  float delta_f;
  s32 delta;
  s32 count;
  if ((gt_fpu_bits(object->f32_58) & 0x300u) == 0x200u)
  {
    level_f = 0.0f;
    if (value2 == '\0')
    {
      time_f = 0.0f;
      object->f32_a0 = object->f32_28;
    }
    else if (0.0f < object->f32_a0)
    {
      time_f = GenNegF(object->f32_a0);
      object->f32_a0 = 0.0f;
      level_f = GenMulF(GenAddF(object->f32_68, 14.0f), object->f32_24);
    }
    else
    {
      level_f = 0.0f;
      time_f = 0.0f;
      object->f32_28 = 0.0f;
      FUN_00248f24(GenMulF(GenAddF(object->f32_68, 14.0f), object->f32_24), object);
    }
  }
  else
  {
    level_f = 0.0f;
    time_f = 0.0f;
    object->f32_a0 = 0.0f;
  }
  if (value3 != '\0')
  {
    frame.slot_78 = object->f32_4c;
    offset_f = object->f32_48;
    frame.slot_7c = object->f32_4;
    rate_f = object->f32_0;
    frame.slot_80 = object->f32_c;
    ctx_ptr = GenPmfFromU32(gt_fpu_bits(object->f32_78));
    count = (s32) gt_fpu_bits(object->f32_9c);
    if (0 < count)
    {
      frame.slot_54 = GenAddF(rate_f, object->f32_8);
      table = GenPmfFromU32(gt_fpu_bits(object->f32_98));
      ptr_a4 = GenPmfFromU32(gt_fpu_bits(object->f32_a4));
      for (delta = 0; delta < count; delta++)
      {
        entry = &((LocalView_p2r9g_b09_00_0024a6f4_entry *) table)[delta];
        frame.slot_98 = entry->u32_8;
        frame.slot_94 = entry->s16_c;
        if ((frame.slot_94 == 2) && (gt_fpu_bits(object->f32_a4) != 0))
        {
          object_ptr = FUN_00249c8c(ptr_a4, frame.slot_98 & 0xffff);
          limit_f = GenAddF(time_f, entry->f32_0);
          value_f = GenAddF(level_f, entry->f32_4);
          range_f = GenAddF(value_f, GenMulF(GenMulF(gt_fpu_cvt_s_w((s32) object_ptr->s16_8), 0.6363636f), object->f32_24));
          amount_f = GenAddF(limit_f, GenMulF(GenMulF(gt_fpu_cvt_s_w((s32) object_ptr->s16_6), 0.6363636f), object->f32_20));
          if (GenAddF(offset_f, limit_f) < frame.slot_54)
          {
            if (rate_f < GenAddF(offset_f, amount_f))
            {
              if (GenAddF(frame.slot_78, value_f) < GenAddF(frame.slot_7c, frame.slot_80))
              {
                if (frame.slot_7c < GenAddF(frame.slot_78, range_f))
                {
                  scale_f = FUN_00249d0c(ptr_a4);
                  factor_f = FUN_00249d24(ptr_a4);
                  frame.slot_84 = GenDivF(gt_fpu_cvt_s_w((s32) object_ptr->s16_2), scale_f);
                  frame.slot_88 = GenDivF(gt_fpu_cvt_s_w((s32) object_ptr->s16_4), factor_f);
                  frame.slot_8c = GenAddF(frame.slot_84, GenDivF(gt_fpu_cvt_s_w((s32) object_ptr->s16_6), scale_f));
                  frame.slot_90 = GenAddF(frame.slot_88, GenDivF(gt_fpu_cvt_s_w((s32) object_ptr->s16_8), factor_f));
                  FUN_00249d3c(ptr_a4);
                  scale_f = object->f32_20;
                  factor_f = object->f32_24;
                  object->f32_84 = 0.0f;
                  delta_f = GenMulF(object->f32_5c, scale_f);
                  weight_f = GenMulF(object->f32_5c, factor_f);
                  object->f32_8c = 0.0f;
                  if ((0.0f < delta_f) || (0.0f < weight_f))
                  {
                    FUN_0024cab8(object, gt_fpu_bits(object->f32_40));
                    FUN_0024ccf4(GenAddF(limit_f, delta_f), GenAddF(value_f, weight_f), GenAddF(amount_f, delta_f), GenAddF(range_f, weight_f), frame.slot_84, frame.slot_88, frame.slot_8c, frame.slot_90, object);
                    factor_f = object->f32_24;
                    scale_f = object->f32_20;
                    weight_f = object->f32_60;
                  }
                  else
                  {
                    weight_f = object->f32_60;
                  }
                  scale_f = GenMulF(weight_f, scale_f);
                  weight_f = GenMulF(weight_f, factor_f);
                  if ((0.0f < scale_f) || (0.0f < weight_f))
                  {
                    frame.slot_58 = GenSubF(limit_f, scale_f);
                    frame.slot_5c = GenSubF(amount_f, scale_f);
                    frame.slot_60 = GenAddF(amount_f, scale_f);
                    delta_f = GenSubF(value_f, weight_f);
                    factor_f = GenSubF(range_f, weight_f);
                    FUN_0024cab8(object, gt_fpu_bits(object->f32_44));
                    frame.slot_64 = GenAddF(range_f, weight_f);
                    weight_f = GenAddF(value_f, weight_f);
                    FUN_0024ccf4(frame.slot_58, delta_f, frame.slot_5c, factor_f, frame.slot_84, frame.slot_88, frame.slot_8c, frame.slot_90, object);
                    FUN_0024ccf4(GenAddF(limit_f, scale_f), delta_f, frame.slot_60, factor_f, frame.slot_84, frame.slot_88, frame.slot_8c, frame.slot_90, object);
                    FUN_0024ccf4(GenAddF(limit_f, scale_f), weight_f, frame.slot_60, frame.slot_64, frame.slot_84, frame.slot_88, frame.slot_8c, frame.slot_90, object);
                    FUN_0024ccf4(frame.slot_58, weight_f, frame.slot_5c, frame.slot_64, frame.slot_84, frame.slot_88, frame.slot_8c, frame.slot_90, object);
                  }
                  FUN_0024cab8(object, gt_fpu_bits(object->f32_3c));
                  FUN_0024ccf4(limit_f, value_f, amount_f, range_f, frame.slot_84, frame.slot_88, frame.slot_8c, frame.slot_90, object);
                }
              }
            }
          }
        }
        else
        {
          FUN_0024c634(ctx_ptr, &frame.slot_98, &frame.slot_a0, &frame.slot_9c);
          limit_f = GenAddF(time_f, entry->f32_0);
          value_f = GenAddF(level_f, entry->f32_4);
          range_f = GenAddF(value_f, GenMulF(object->f32_24, 14.0f));
          amount_f = GenAddF(limit_f, GenMulF(GenMulF(GenDivF(14.0f, (float) frame.slot_9c), (float) frame.slot_a0), object->f32_20));
          if (!(frame.slot_54 <= GenAddF(offset_f, limit_f)))
          {
            if (rate_f < GenAddF(offset_f, amount_f))
            {
              if (GenAddF(frame.slot_78, value_f) < GenAddF(frame.slot_7c, frame.slot_80))
              {
                if (frame.slot_7c < GenAddF(frame.slot_78, range_f))
                {
                  FUN_0024cac0(object, gt_fpu_bits(object->f32_78), &frame.slot_98);
                  scale_f = object->f32_20;
                  factor_f = object->f32_24;
                  delta_f = GenMulF(object->f32_5c, scale_f);
                  weight_f = GenMulF(object->f32_5c, factor_f);
                  if ((0.0f < delta_f) || (0.0f < weight_f))
                  {
                    FUN_0024cab8(object, gt_fpu_bits(object->f32_40));
                    FUN_0024cea8(GenAddF(limit_f, delta_f), GenAddF(value_f, weight_f), GenAddF(amount_f, delta_f), GenAddF(range_f, weight_f), object);
                    factor_f = object->f32_24;
                    scale_f = object->f32_20;
                    weight_f = object->f32_60;
                  }
                  else
                  {
                    weight_f = object->f32_60;
                  }
                  scale_f = GenMulF(weight_f, scale_f);
                  weight_f = GenMulF(weight_f, factor_f);
                  if ((0.0f < scale_f) || (0.0f < weight_f))
                  {
                    frame.slot_68 = GenSubF(limit_f, scale_f);
                    frame.slot_6c = GenSubF(amount_f, scale_f);
                    frame.slot_70 = GenAddF(amount_f, scale_f);
                    delta_f = GenSubF(value_f, weight_f);
                    factor_f = GenSubF(range_f, weight_f);
                    FUN_0024cab8(object, gt_fpu_bits(object->f32_44));
                    frame.slot_74 = GenAddF(range_f, weight_f);
                    weight_f = GenAddF(value_f, weight_f);
                    FUN_0024cea8(frame.slot_68, delta_f, frame.slot_6c, factor_f, object);
                    FUN_0024cea8(GenAddF(limit_f, scale_f), delta_f, frame.slot_70, factor_f, object);
                    FUN_0024cea8(GenAddF(limit_f, scale_f), weight_f, frame.slot_70, frame.slot_74, object);
                    FUN_0024cea8(frame.slot_68, weight_f, frame.slot_6c, frame.slot_74, object);
                  }
                  FUN_0024cab8(object, gt_fpu_bits(object->f32_3c));
                  FUN_0024cea8(limit_f, value_f, amount_f, range_f, object);
                }
              }
            }
          }
        }
      }
    }
  }
  object->f32_9c = 0.0f;
  object->f32_28 = GenAddF(time_f, object->f32_28);
  object->f32_2c = GenAddF(level_f, object->f32_2c);
  return;
}
