/* GT PSP EBOOT 0x000aacc8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000aacc8_op(GenObj_rem_arg0_beb01b *value)
{
  GenFrame_000aacc8 frame;
  GenObj_rem_000aacc8_tmp *entry;
  GenObj_rem_000aacc8_fval *entry2;
  void *handle;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  handle = &value->f_3c;
  fvalue3 = 1.0f;
  gen_callee_00363c24(value->f_14, &frame.f_90, &frame.f_8c);
  frame.f_40 = -frame.f_90;
  entry = ((void *) (((void *) value) + (value->f_3dc * 0x28))) + 0x280;
  frame.f_44 = frame.f_90;
  frame.f_3c = frame.f_8c;
  frame.f_48 = frame.f_8c;
  entry2 = GT_LOAD_P(GenObj_rem_000aacc8_fval, entry->f_28);
  frame.f_68 = entry2->f_0 - value->f_8;
  frame.f_64 = (-entry2->f_8) - value->f_c;
  gen_callee_00346d90(&frame.f_78, &frame.f_48, ((void *) entry) + 0x14);
  frame.f_6c = value->f_40 + (value->f_48 * frame.f_68);
  frame.f_70 = value->f_3c - (value->f_48 * frame.f_64);
  gen_callee_000a9680(value, &frame.f_80, &frame.f_70, &frame.f_78, &frame.f_68);
  gen_callee_000a8a78(value, &frame.f_80, &frame.f_70, &frame.f_60);
  fvalue4 = value->f_48;
  fvalue = (float) gen_callee2_00346bec(&frame.f_68, &frame.f_80);
  frame.f_84 = frame.f_7c + frame.f_5c;
  frame.f_88 = frame.f_80 + frame.f_60;
  value->f_48 = fvalue4 + (fvalue * (fvalue3 / value->f_430));
  frame.f_80 = frame.f_88;
  frame.f_7c = frame.f_84;
  gen_callee_00346560(fvalue3 / value->f_42c, &frame.f_88);
  gen_callee_00346c0c(handle, handle, &frame.f_88);
  fvalue = value->f_44;
  fvalue3 = fvalue + (frame.f_58 * (fvalue3 / value->f_42c));
  value->f_44 = fvalue3;
  if (fvalue < 0.0f)
  {
    if (fvalue3 <= 0.0f)
      goto label_1;
  }
  else
    if (0.0f <= fvalue3)
    goto label_1;
  fvalue3 = 0.0f;
  value->f_44 = GenBitsF32((u32) 0);
  label_1:
  if (0.0f < fvalue3)
  {
    fvalue = (float) gen_callee2_00346708(handle);
    if (5.0f < GenSqrtF(fvalue))
    {
      value->f_44 = -value->f_44;
      entry = (void *) GT_LOAD_P(void, value->f_3fc_ptr);
    }
    else
    {
      entry = (void *) GT_LOAD_P(void, value->f_3fc_ptr);
    }
  }
  else
  {
    entry = (void *) GT_LOAD_P(void, value->f_3fc_ptr);
  }

  if (entry != 0)
  {
    value->f_40c = -frame.f_78;
    value->f_414 = GenBitsF32((u32) frame.f_74);
    value->f_410 = 0;
    fvalue2 = gen_callee2_00346bcc(&frame.f_80, &frame.f_80);
    fvalue3 = value->f_24;
    frame.f_4c = -frame.f_64;
    value->f_418 = fvalue2;
    value->f_400 = frame.f_68 + value->f_1c;
    frame.f_54 = frame.f_68;
    frame.f_50 = 0;
    fvalue = (float) gen_callee_001512e8(value->f_3fc);
    value->f_404 = (fvalue3 + 0.0f) + (fvalue * 0.3f);
    value->f_408 = frame.f_4c - value->f_20;
    value->f_43f = 1;
  }
  fvalue = (float) gen_callee2_00346708(&frame.f_80);
  return GenSqrtF(fvalue);
}
