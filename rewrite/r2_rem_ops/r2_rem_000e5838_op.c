/* GT PSP EBOOT 0x000e5838 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e5838_op(GenObj_rem_arg0_4e614a *value, s32 value2, s32 value3)
{
  GenFrame_000e5838 frame;
  u64 word;
  GenObj_rem_000e5838_tmp2 *entry;
  u32 *handle;
  void *handle2;
  void *handle3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  frame.f_58 = 0;
  frame.f_54 = 0;
  frame.f_50 = 0;
  frame.f_4c = 0;
  if (value2 == value3)
  {
    label_1:
    fvalue4 = 1.0f;

  }
  else
  {
    handle3 = ((void *) value) + 4;
    entry = gen_callee_98e7f1_000d6788(value, value2);
    frame.f_58 = entry->f_14;
    handle = gen_callee_98e7f1_000d6788(value, value2);
    frame.f_54 = *handle;
    entry = gen_callee_98e7f1_000d6788(value, value3);
    frame.f_50 = entry->f_14;
    handle = gen_callee_98e7f1_000d6788(value, value3);
    frame.f_4c = *handle;
    entry = gen_callee_fcd66c_000d0c9c(handle3);
    if (entry != 0)
    {
      entry = gen_callee_98e7f1_000d6788(value, value2);
      frame.f_58 = entry->f_18;
      entry = gen_callee_98e7f1_000d6788(value, value3);
      frame.f_50 = entry->f_18;
    }
    handle2 = gen_callee_f88f71_000d75c4(value);
    fvalue = gen_callee_3a613a_000f7028(handle2);
    frame.f_40 = gen_callee_b25a4f_000ccf98(fvalue, &frame.f_58, &frame.f_50);
    fvalue4 = r2_bits_f32((u32) (frame.f_40 >> 32));
    if ((((s32) frame.f_40) < 0) || ((handle2 = 0, word = frame.f_40, fvalue4 < 0.0f)))
    {
      handle2 = (void *) 1;
      word = (((u64) r2_f32_bits(GenNegF(fvalue4))) << 32) | ((u32) (-((s32) frame.f_40)));
    }
    fvalue4 = r2_bits_f32((u32) (word >> 32));
    if (((s32) word) < 1)
    {
      fvalue = (float) gen_callee_c25027_000d0f64(handle3, handle2);
      if (fvalue4 < fvalue)
      {
        fvalue = (float) gen_callee_f6b36f_000d0f00(handle3, handle2);
        if (fvalue < fvalue4)
        {
          fvalue = (float) gen_callee_f6b36f_000d0f00(handle3, handle2);
          fvalue2 = (float) gen_callee_c25027_000d0f64(handle3, handle2);
          fvalue3 = (float) gen_callee_f6b36f_000d0f00(handle3, handle2);
          fvalue2 = GenSubF(fvalue2, fvalue3);
          fvalue3 = (float) gen_callee_de0471_000d0e84(handle3, handle2);
          fvalue4 = GenAddF(GenMulF(GenDivF(GenSubF(fvalue4, fvalue), fvalue2), fvalue3), 1.0f);
          goto label_2;
        }
        goto label_1;
      }
    }
    fvalue4 = (float) gen_callee_de0471_000d0e84(handle3, handle2);
    fvalue4 = GenAddF(fvalue4, 1.0f);
  }
  label_2:
  entry = gen_callee_98e7f1_000d6788(value, value3);

  entry->f_50 = fvalue4;
  GT_LOAD_FN(GenVfn_000e5838_1, GT_LOAD_P(GenVt_000e5838_obj1, ((GenObj_rem_000e5838_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_74)(fvalue4, GT_LOAD_P(void, value->f_148), value3);
  return;
}
