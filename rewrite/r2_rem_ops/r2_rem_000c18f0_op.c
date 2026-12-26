/* GT PSP EBOOT 0x000c18f0 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000c18f0_op(float fvalue, float fvalue2, float value3_f, float value4, GenObj_rem_arg4_c5828b *object5, float *object6, float *object7, u32 *object8, float *object9, u32 *object10, u32 *object11, u32 value12, u32 value13, u32 value14)
{
  u32 value3 = gt_fpu_bits(value3_f);
  GenFrame_000c18f0 frame;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  (void) value12;
  GT_STORE_P(frame.f_70 , (void *) object8);
  gen_callee_001505bc(&frame.f_a8);
  frame.f_a0 = -fvalue2;
  frame.f_78 = value13;
  frame.f_74 = value14;
  frame.f_b0 = value13;
  frame.f_ac = value14;
  frame.f_a8 = fvalue;
  frame.f_a4 = value3;
  GT_LOAD_FN(GenVfn_000c18f0_1, GT_LOAD_P(GenVt_000c18f0_object5, object5->f_0)->f_8)(object5, &frame.f_a8);
  GT_LOAD_P(GenObj_rem_GenObjNest_000c18f0_1, frame.f_70)->f_0 = 0;
  frame.f_b0 = frame.f_78;
  frame.f_ac = frame.f_74;
  *object7 = 0;
  if (frame.f_7c == '\0')
  {
    *object6 = frame.f_9c;
    *object11 = frame.f_79 & 1;
    fvalue3 = GenBitsF32((u32) gen_callee_00150618(&frame.f_a8));
    *object9 = fvalue3;
    *object10 = (u32) frame.f_7a;
    fvalue4 = (float) gen_callee_00345cc8(value4);
    fvalue4 = fvalue4 * 0.5f;
    fvalue5 = (float) gen_callee_003459b8(value4);
    fvalue5 = fvalue5 * 0.5f;
    fvalue6 = (float) gen_callee_000c1834(fvalue - fvalue4, fvalue2 + fvalue5, value3_f, object5, &frame.f_b0, &frame.f_c0);
    fvalue7 = (float) gen_callee_000c1834(fvalue + fvalue4, fvalue2 - fvalue5, value3_f, object5, &frame.f_b0, &frame.f_bc);
    fvalue8 = (float) gen_callee_000c1834(fvalue - fvalue5, fvalue2 - fvalue4, value3_f, object5, &frame.f_b0, &frame.f_b8);
    fvalue4 = (float) gen_callee_000c1834(fvalue + fvalue5, fvalue2 + fvalue4, value3_f, object5, &frame.f_b0, &frame.f_b4);
    if ((frame.f_c0 == 0) || (frame.f_bc == 0))
    {
      if ((frame.f_b8 == 0) || ((fvalue3 = GenBitsF32((u32) 0), frame.f_b4 == 0)))
      {
        if (frame.f_c0 == 0)
        {
          if (frame.f_bc == 0)
          {
            fvalue3 = gen_callee_00346430(fvalue6 - fvalue7, 1.0f);
            *object7 = fvalue3;
          }
          else
          {
            fvalue3 = gen_callee_00346430(fvalue6 - frame.f_9c, 0.5f);
            *object7 = fvalue3;
          }
        }
        else
        {
          fvalue3 = gen_callee_00346430(frame.f_9c - fvalue7, 0.5f);
          *object7 = fvalue3;
        }
        if (frame.f_b8 == 0)
        {
          frame.f_9c = fvalue8 - frame.f_9c;
          if (frame.f_b4 == 0)
          {
            fvalue3 = gen_callee_00346430(fvalue8 - fvalue4, 1.0f);
            GT_LOAD_P(GenObj_rem_GenObjNest_000c18f0_1, frame.f_70)->f_0 = gt_fpu_bits(fvalue3);
            return 1;
          }
        }
        else
        {
          frame.f_9c = frame.f_9c - fvalue4;
        }
        fvalue9 = gen_callee_00346430(frame.f_9c, 0.5f);
        fvalue3 = GenBitsF32((u32) 1);
        GT_LOAD_P(GenObj_rem_GenObjNest_000c18f0_1, frame.f_70)->f_0 = gt_fpu_bits(fvalue9);
      }
    }
    else
    {
      fvalue3 = GenBitsF32((u32) 0);
    }
  }
  else
  {
    fvalue3 = GenBitsF32((u32) 0);
    *object6 = 0.0f;
    *object11 = 0;
    *object9 = 0;
    *object10 = 0;
  }
  return gt_fpu_bits(fvalue3);
}
