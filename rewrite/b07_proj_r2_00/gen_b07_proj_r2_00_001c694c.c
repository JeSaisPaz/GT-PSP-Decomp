/* GT PSP EBOOT 0x001c694c - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c694c(Arg0Object_d5b6fb *value, u32 value2)
{
  Frame_001c694c frame;
  s32 state;
  s32 status;
  s32 offset;
  s32 delta;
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
  state = FUN_001633f4(value);
  if (state == 0)
  {
    FUN_001fdc30(value, value2);
  }
  else
  {
    FUN_fix6755f4_00209048(value, &frame.slot_60, 0, &frame.slot_5c, 0);
    FUN_b940_0016635c(value, 0, 0, &frame.slot_80, &frame.slot_7c);
    FUN_00162da4(value, &frame.slot_68, &frame.slot_64);
    level_f = 0.0f;
    if (0 < value->f32_15c)
    {
      level_f = GenDivF(GenSubF(frame.slot_80, frame.slot_68), gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_15c)));
    }
    offset_f = 0.0f;
    if (0 < value->f32_160)
    {
      offset_f = GenDivF(GenSubF(frame.slot_7c, frame.slot_64), gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_160)));
    }
    state = value->s32_f4;
    ratio_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60));
    weight_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_5c));
    rate_f = value->f32_124;
    time_f = value->f32_128;
    if (state != 0)
    {
      offset = 0;
      delta = 0;
      do
      {
        status = FUN_001fc448(value, state);
        if (status != 0)
        {
          FUN_fe81_001677ac(state, &frame.slot_80, &frame.slot_7c);
          FUN_420f_fix46d76a_00162b20(state, &frame.slot_78, &frame.slot_74, &frame.slot_70, &frame.slot_6c);
          frame.slot_68 = GenAddF(GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_78)), frame.slot_80), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_74)));
          frame.slot_64 = GenAddF(GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_70)), frame.slot_7c), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_6c)));
          FUN_00163380(state, &frame.slot_58, &frame.slot_54);
          factor_f = *((float *) (((u8 *) GT_LOAD_P(void, value->voidptr_12c)) + (offset * 4)));
          delta_f = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_78)));
          if ((*((s8 *) (((u8 *) GT_LOAD_P(void, value->voidptr_144)) + offset))) != '\0')
          {
            factor_f = GenAddF(factor_f, level_f);
            status = FUN_6e44_00162434(state);
            if (status == 0)
            {
              delta_f = GenAddF(ratio_f, GenMulF(GenSubF(factor_f, frame.slot_68), frame.slot_58));
            }
            else
            {
              frame.slot_80 = GenSubF(factor_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_78) + (s32) gt_fpu_bits(frame.slot_74)));
            }
          }
          value_f = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_70)));
          scale_f = *((float *) (((u8 *) GT_LOAD_P(void, value->voidptr_138)) + (delta * 4)));
          if ((*((s8 *) (((u8 *) GT_LOAD_P(void, value->voidptr_150)) + delta))) != '\0')
          {
            scale_f = GenAddF(scale_f, offset_f);
            status = FUN_6e44_00162370(state);
            if (status == 0)
            {
              value_f = GenAddF(weight_f, GenMulF(GenSubF(scale_f, frame.slot_64), frame.slot_54));
            }
            else
            {
              frame.slot_7c = GenSubF(scale_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_70) + (s32) gt_fpu_bits(frame.slot_6c)));
            }
          }
          FUN_00209124(delta_f, value_f, frame.slot_80, frame.slot_7c, value, state);
          offset = offset + 1;
          ratio_f = GenAddF(ratio_f, GenAddF(factor_f, rate_f));
          if (offset == value->s32_120)
          {
            delta = delta + 1;
            offset = 0;
            weight_f = GenAddF(weight_f, GenAddF(scale_f, time_f));
            ratio_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60));
          }
        }
        FUN_001fdb7c(value, value2, state);
        state = FUN_6e44_00164a38(state);
      }
      while (state != 0);
    }
  }
  return;
}
