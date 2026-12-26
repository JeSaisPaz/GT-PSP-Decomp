/* GT PSP EBOOT 0x000ee0e4 - leaf helper */
#include "p3_alclean_03.h"
void p3al_p3_alclean_03_000ee0e4(float fvalue, void *value2, Arg2Object_c234fa *object3)
{
  Frame_000ee0e4 frame;
  u8 word;
  u16 value;
  u32 result;
  void *aux_ptr;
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
  level_f = object3->f32_1c;
  time_f = object3->f32_20;
  offset_f = object3->f32_24;
  frame.slot_a0 = GenSubF(object3->f32_0, GenMulF(level_f, fvalue));
  frame.slot_9c = GenSubF(object3->f32_4, GenMulF(fvalue, time_f));
  frame.slot_98 = GenSubF(object3->f32_8, GenMulF(fvalue, offset_f));
  frame.slot_94 = level_f;
  frame.slot_90 = time_f;
  frame.slot_8c = offset_f;
  value_f = (float) FUN_a96f_00346720(&frame.slot_94);
  limit_f = GenSqrtF(value_f);
  rate_f = GenAddF(GenMulF((float) (*(u8 *) (void *) (((u8 *) object3) + 0x42)), -0.003921569f), 1.0f);
  FUN_003465e8(GenDivF(1.0f, limit_f), &frame.slot_94);
  if (object3->s8_40 != '\0')
  {
    offset = 0;
    aux_ptr = value2 + 0x840;
    value = object3->u16_46;
    while (1)
    {
      delta_f = GenDivF(GenSubF((float) value, 5.0f), 30.0f);
      if (delta_f < 0.0f)
      {
        delta_f = 0.0f;
      }
      else
        if (1.0f < delta_f)
      {
        delta_f = 1.0f;
      }
      scale_f = (float) FUN_003b5130(0.0f, 1.0f, aux_ptr);
      if (scale_f <= delta_f)
      {
        delta_f = (float) FUN_bb1e_003b5130(rate_f, 1.0f, aux_ptr);
        value = object3->u16_44;
        scale_f = GenAddF(GenMulF(delta_f, 150.0f), 1050.0f);
        delta_f = (float) FUN_bb1e_003b5130(rate_f, 1.0f, aux_ptr);
        frame.slot_88 = level_f;
        frame.slot_84 = time_f;
        frame.slot_80 = offset_f;
        if ((*(u8 *) (void *) (((u8 *) object3) + 0x41)) != '\0')
        {
          frame.slot_78 = (float) FUN_bb1e_003b5130(rate_f, 1.0f, aux_ptr);
          frame.slot_78 = GenMulF(limit_f, frame.slot_78);
          frame.slot_7c = 0;
          weight_f = GenMulF((float) (*(u8 *) (void *) (((u8 *) object3) + 0x41)), 0.003921569f);
          frame.slot_74 = 0;
          result = FUN_0031ad60(aux_ptr);
          ratio_f = (float) FUN_0031aff8(result);
          result = FUN_0031ad60(aux_ptr);
          factor_f = (float) FUN_0031aff8(result);
          FUN_003480f8(GenMulF(weight_f, GenMulF(ratio_f, 3.1415927f)), GenMulF(factor_f, 6.2831855f), frame.slot_70);
          FUN_00347a68(frame.slot_70, &frame.slot_88, &frame.slot_7c);
          ratio_f = (float) FUN_00346720(&frame.slot_7c);
          FUN_c667_003465e8(GenDivF(1.0f, GenSqrtF(ratio_f)), &frame.slot_7c);
          FUN_0034be74(frame.slot_70, &frame.slot_7c, &frame.slot_94);
          FUN_00347aa8(frame.slot_70, &frame.slot_88);
        }
        ratio_f = (float) FUN_003b5130(-1.0f, 1.0f, aux_ptr);
        frame.slot_a0 = GenAddF(frame.slot_a0, GenMulF(ratio_f, object3->f32_28));
        frame.slot_9c = GenAddF(frame.slot_9c, GenMulF(ratio_f, object3->f32_2c));
        frame.slot_98 = GenAddF(frame.slot_98, GenMulF(ratio_f, object3->f32_30));
        ratio_f = (float) FUN_003b5130(-1.0f, 1.0f, aux_ptr);
        frame.slot_a0 = GenAddF(frame.slot_a0, GenMulF(ratio_f, object3->f32_34));
        frame.slot_9c = GenAddF(frame.slot_9c, GenMulF(ratio_f, object3->f32_38));
        frame.slot_98 = GenAddF(frame.slot_98, GenMulF(ratio_f, object3->f32_3c));
        FUN_000f1d20(scale_f, GenMulF(GenMulF((float) value, 0.001f), delta_f), value2 + 0x844, &frame.slot_a0, &frame.slot_88, ((void *) object3) + 0xc);
        word = object3->u8_40;
      }
      else
      {
        word = object3->u8_40;
      }
      offset = offset + 1;
      if (((s32) ((u32) word)) <= offset)
        break;
      value = object3->u16_46;
    }

  }
  return;
}
