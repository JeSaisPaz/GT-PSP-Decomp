/* GT PSP EBOOT 0x001f7c08 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001f7c08(Arg0Object_31f1b8 *value, u32 value2)
{
  Frame_001f7c08 frame;
  s32 state;
  s32 status;
  u32 result;
  float *aux_ptr;
  float *temp_ptr;
  float *call_ptr;
  float *data_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  state = FUN_001633f4(value);
  if (state == 0)
  {
    FUN_001fdc30(value, value2);
  }
  else
  {
    FUN_fix9c9b6b_00209048(value, &frame.slot_68, &frame.slot_64, &frame.slot_60, frame.slot_5c);
    FUN_0016635c(value, 0, 0, &frame.slot_80, &frame.slot_7c);
    state = value->s32_f4;
    time_f = GenSubF(frame.slot_80, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_64)));
    rate_f = GenSubF(frame.slot_7c, gt_fpu_cvt_s_w(frame.slot_5c[0]));
    ratio_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68));
    weight_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60));
    if (state != 0)
    {
      level_f = 0.5f;
      do
      {
        status = FUN_23e6_001fc448(value, state);
        if (status != 0)
        {
          FUN_7f4e_0016635c(state, &frame.slot_88, &frame.slot_84, 0, 0);
          FUN_fe81_001677ac(state, &frame.slot_80, &frame.slot_7c);
          FUN_420f_fix735b66_00162b20(state, &frame.slot_68, &frame.slot_64, &frame.slot_60, frame.slot_5c);
          delta_f = GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60) + (s32) frame.slot_5c[0]), frame.slot_7c);
          factor_f = GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68) + (s32) gt_fpu_bits(frame.slot_64)), frame.slot_80);
          FUN_0016326c(state, &frame.slot_90, &frame.slot_8f);
          FUN_001632c8(state, &frame.slot_8e, &frame.slot_8d);
          FUN_00163380(state, &frame.slot_78, &frame.slot_74);
          FUN_00162c70(state, &frame.slot_70, &frame.slot_6c);
          frame.slot_8c = '\0';
          frame.slot_8b[0] = '\0';
          result = FUN_6e44_00164a38(state);
          FUN_001f7b78(value, result, &frame.slot_8c, frame.slot_8b);
          status = FUN_001630a0(state);
          if (status == 1)
          {
            if (frame.slot_90 == '\0')
            {
              value_f = 0.0f;
              frame.slot_88 = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
            }
            else
            {
              value_f = GenSubF(GenSubF(time_f, ratio_f), frame.slot_70);
              if (frame.slot_8c != '\0')
              {
                value_f = GenMulF(value_f, level_f);
              }
              frame.slot_88 = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
              if (frame.slot_8e == '\0')
              {
                frame.slot_88 = GenAddF(frame.slot_88, GenMulF(value_f, frame.slot_78));
              }
              else
              {
                frame.slot_80 = GenSubF(value_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68) + (s32) gt_fpu_bits(frame.slot_64)));
              }
            }
            if (frame.slot_8f == '\0')
            {
              if (GenSubF(GenSubF(rate_f, weight_f), delta_f) <= 0.0f)
              {
                delta_f = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
              }
              else
              {
                delta_f = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
                if ((GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60))) <= frame.slot_84) && ((scale_f = GenSubF(GenSubF(rate_f, gt_fpu_cvt_s_w(frame.slot_5c[0])), frame.slot_7c), delta_f = frame.slot_84, scale_f < frame.slot_84)))
                {
                  delta_f = scale_f;
                }
              }
            }
            else
              if (frame.slot_8d == '\0')
            {
              delta_f = GenAddF(GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60))), GenMulF(GenSubF(GenSubF(rate_f, weight_f), delta_f), frame.slot_74));
            }
            else
            {
              frame.slot_7c = GenSubF(GenSubF(rate_f, weight_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60) + (s32) frame.slot_5c[0]));
              delta_f = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
            }
            frame.slot_84 = delta_f;
            ratio_f = GenAddF(GenAddF(ratio_f, value_f), factor_f);
          }
          else
            if (status < 2)
          {
            if (status == 0)
            {
              if (frame.slot_90 == '\0')
              {
                if (GenSubF(GenSubF(time_f, ratio_f), factor_f) <= 0.0f)
                {
                  factor_f = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
                }
                else
                {
                  factor_f = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
                  if ((GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68))) <= frame.slot_88) && ((value_f = GenSubF(GenSubF(time_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_64))), frame.slot_80), factor_f = frame.slot_88, value_f < frame.slot_88)))
                  {
                    factor_f = value_f;
                  }
                }
              }
              else
                if (frame.slot_8e == '\0')
              {
                factor_f = GenAddF(GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68))), GenMulF(GenSubF(GenSubF(time_f, ratio_f), factor_f), frame.slot_78));
              }
              else
              {
                frame.slot_80 = GenSubF(GenSubF(time_f, ratio_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68) + (s32) gt_fpu_bits(frame.slot_64)));
                factor_f = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
              }
              frame.slot_88 = factor_f;
              if (frame.slot_8f == '\0')
              {
                factor_f = 0.0f;
                frame.slot_84 = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
              }
              else
              {
                factor_f = GenSubF(GenSubF(rate_f, weight_f), frame.slot_6c);
                if (frame.slot_8b[0] != '\0')
                {
                  factor_f = GenMulF(factor_f, level_f);
                }
                frame.slot_84 = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
                if (frame.slot_8d == '\0')
                {
                  frame.slot_84 = GenAddF(frame.slot_84, GenMulF(factor_f, frame.slot_74));
                }
                else
                {
                  frame.slot_7c = GenSubF(factor_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60) + (s32) frame.slot_5c[0]));
                }
              }
              weight_f = GenAddF(GenAddF(weight_f, factor_f), delta_f);
            }
          }
          else
            if (status == 2)
          {
            if (frame.slot_90 == '\0')
            {
              value_f = 0.0f;
              frame.slot_88 = GenAddF(GenSubF(time_f, factor_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
            }
            else
            {
              value_f = GenSubF(GenSubF(time_f, ratio_f), frame.slot_70);
              if (frame.slot_8c != '\0')
              {
                value_f = GenMulF(value_f, level_f);
              }
              frame.slot_88 = GenAddF(GenAddF(ratio_f, GenSubF(frame.slot_70, factor_f)), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
              if (frame.slot_8e == '\0')
              {
                frame.slot_88 = GenAddF(frame.slot_88, GenMulF(value_f, frame.slot_78));
              }
              else
              {
                frame.slot_80 = GenSubF(value_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68) + (s32) gt_fpu_bits(frame.slot_64)));
              }
            }
            if (frame.slot_8f == '\0')
            {
              if (GenSubF(GenSubF(rate_f, weight_f), delta_f) <= 0.0f)
              {
                delta_f = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
              }
              else
              {
                delta_f = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
                if ((GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60))) <= frame.slot_84) && ((scale_f = GenSubF(GenSubF(rate_f, gt_fpu_cvt_s_w(frame.slot_5c[0])), frame.slot_7c), delta_f = frame.slot_84, scale_f < frame.slot_84)))
                {
                  delta_f = scale_f;
                }
              }
            }
            else
              if (frame.slot_8d == '\0')
            {
              delta_f = GenAddF(GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60))), GenMulF(GenSubF(GenSubF(rate_f, weight_f), delta_f), frame.slot_74));
            }
            else
            {
              frame.slot_7c = GenSubF(GenSubF(rate_f, weight_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60) + (s32) frame.slot_5c[0]));
              delta_f = GenAddF(weight_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
            }
            frame.slot_84 = delta_f;
            time_f = GenSubF(time_f, GenAddF(value_f, factor_f));
          }
          else
            if (status == 3)
          {
            if (frame.slot_90 == '\0')
            {
              if (GenSubF(GenSubF(time_f, ratio_f), factor_f) <= 0.0f)
              {
                factor_f = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
              }
              else
              {
                factor_f = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
                if ((GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68))) <= frame.slot_88) && ((value_f = GenSubF(GenSubF(time_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_64))), frame.slot_80), factor_f = frame.slot_88, value_f < frame.slot_88)))
                {
                  factor_f = value_f;
                }
              }
            }
            else
              if (frame.slot_8e == '\0')
            {
              factor_f = GenAddF(GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68))), GenMulF(GenSubF(GenSubF(time_f, ratio_f), factor_f), frame.slot_78));
            }
            else
            {
              frame.slot_80 = GenSubF(GenSubF(time_f, ratio_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68) + (s32) gt_fpu_bits(frame.slot_64)));
              factor_f = GenAddF(ratio_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_68)));
            }
            frame.slot_88 = factor_f;
            if (frame.slot_8f == '\0')
            {
              factor_f = 0.0f;
              frame.slot_84 = GenAddF(GenSubF(rate_f, delta_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
            }
            else
            {
              factor_f = GenSubF(GenSubF(rate_f, weight_f), frame.slot_6c);
              if (frame.slot_8b[0] != '\0')
              {
                factor_f = GenMulF(factor_f, level_f);
              }
              frame.slot_84 = GenAddF(GenAddF(weight_f, GenSubF(frame.slot_6c, delta_f)), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60)));
              if (frame.slot_8d == '\0')
              {
                frame.slot_84 = GenAddF(frame.slot_84, GenMulF(factor_f, frame.slot_74));
              }
              else
              {
                frame.slot_7c = GenSubF(factor_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_60) + (s32) frame.slot_5c[0]));
              }
            }
            rate_f = GenSubF(rate_f, GenAddF(factor_f, delta_f));
          }
          status = FUN_00162fb0(state);
          data_ptr = (float *) ((__INTPTR_TYPE__) GenBitsF32((u32) 0));
          if (status != 0)
          {
            data_ptr = &frame.slot_88;
          }
          call_ptr = &frame.slot_84;
          status = FUN_00162fec(state);
          if (status == 0)
          {
            call_ptr = (float *) ((__INTPTR_TYPE__) GenBitsF32((u32) 0));
          }
          status = FUN_00163028(state);
          temp_ptr = (float *) ((__INTPTR_TYPE__) GenBitsF32((u32) 0));
          if (status != 0)
          {
            temp_ptr = &frame.slot_80;
          }
          status = FUN_00163064(state);
          aux_ptr = (float *) ((__INTPTR_TYPE__) GenBitsF32((u32) 0));
          if (status != 0)
          {
            aux_ptr = &frame.slot_7c;
          }
          FUN_001669c4(state, data_ptr, call_ptr, temp_ptr, aux_ptr);
        }
        FUN_001fdb7c(value, value2, state);
        state = FUN_6e44_00164a38(state);
      }
      while (state != 0);
    }
  }
  return;
}
