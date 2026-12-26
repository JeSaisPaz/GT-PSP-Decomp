/* GT PSP EBOOT 0x002ce8a8 - leaf helper */
#include "gen_bulk2_2c_a.h"
#include "../include/gt_fpu.h"

void gen_2c_a_002ce8a8(GenObj_2c_a_arg0_74d231 *value, GenObj_2c_a_arg1_d5b719 *object2)
{
  GenFrame_002ce8a8 frame;
  void *handle;
  GenObj_2c_a_002ce8a8_tmp2 *entry;
  s32 result;
  float fvalue;
  u32 result2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  entry = GT_LOAD_P(GenObj_2c_a_002ce8a8_tmp2, object2->f_4);
  handle = ((void *) entry) + 0x20;
  GT_LOAD_FN(GenVfn_002ce8a8_1, GT_LOAD_P(GenVt_002ce8a8_object2, object2->f_0)->f_8)(gt_fpu_from_bits(entry->f_54), object2, 0);
  object2->f_10 = entry->f_50;
  result = gt_fpu_bits(gen_callee_002cd1e4(((void *) value) + 0x210, ((void *) value) + 0x234, handle, ((void *) entry) + 0x2c));
  object2->f_14 = result;
  gen_callee2_00346a68(frame.f_90, handle, ((void *) value) + 0x210);
  fvalue = (float) gen_callee_00346720(frame.f_90);
  fvalue5 = fvalue * (1.0f / GenSqrtF(fvalue));
  gen_callee_003465e8(1.0f / GenSqrtF(fvalue), frame.f_90);
  gen_callee_0034a734(frame.f_70, ((void *) value) + 0x1d0);
  gen_callee_00346ce0(&frame.f_84, frame.f_70, handle);
  fvalue4 = -frame.f_7c;
  fvalue = frame.f_84;
  if ((GenSqrtF((frame.f_84 * frame.f_84) + (frame.f_7c * frame.f_7c)) / value->f_254) < 1.0f)
  {
    fvalue = frame.f_84 / value->f_254;
    fvalue4 = gt_fpu_from_bits((gt_fpu_bits(GenSqrtF(1.0f - (fvalue * fvalue))) & 0x7fffffffu) | (gt_fpu_bits(fvalue4) & 0x80000000u));
  }
  if (value->f_27a == '\0')
  {
    fvalue4 = __builtin_fabsf(fvalue4);
  }
  fvalue = (float) gen_callee_00346430(fvalue, fvalue4);
  object2->f_18 = (s32) gt_fpu_bits(fvalue * 0.63661975f);
  fvalue = entry->f_60;
  if (entry->f_64 < 1.0f)
  {
    frame.f_84 = entry->f_38;
    frame.f_80 = entry->f_3c;
    frame.f_7c = entry->f_40;
    result2 = gt_fpu_bits(gen_callee_003469a0(frame.f_90, &frame.f_84));
    fvalue4 = (float) gen_callee_00345f3c(gt_fpu_from_bits(result2));
    if (entry->f_6c <= fvalue4)
    {
      handle = (void *) GT_LOAD_P(GenVt_002ce8a8_object2, object2->f_0);
      goto label_1;
    }
    fvalue3 = entry->f_68;
    fvalue2 = entry->f_64;
    if (fvalue3 < fvalue4)
    {
      fvalue4 = (fvalue4 - fvalue3) / (entry->f_6c - fvalue3);
      if (fvalue4 < 0.0f)
      {
        fvalue4 = 0.0f;
      }
      else
        if (1.0f <= fvalue4)
      {
        fvalue4 = 1.0f;
      }
      fvalue2 = fvalue2 + (fvalue4 * (1.0f - fvalue2));
    }
    fvalue = fvalue * fvalue2;
  }
  handle = (void *) GT_LOAD_P(GenVt_002ce8a8_object2, object2->f_0);
  label_1:
  GT_LOAD_FN(GenVfn_002ce8a8_2, GT_LOAD_P(GenVt_002ce8a8_object2, object2->f_0)->f_c)(fvalue, object2, 0);

  if (fvalue5 < entry->f_70)
  {
    fvalue5 = entry->f_70;
  }
  handle = (void *) GT_LOAD_P(GenVt_002ce8a8_object2, object2->f_0);
  fvalue = (float) gen_callee_002ce3e4(fvalue5, gt_fpu_from_bits(value->f_260), value);
  GT_LOAD_FN(GenVfn_002ce8a8_2, ((GenVt_002ce8a8_object2 *) handle)->f_c)(fvalue * value->f_244, object2, 1);
  return;
}
