/* GT PSP EBOOT 0x000cbeb0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000cbeb0_op(GenObj_rem_arg0_e9ddcd *object, GenObj_rem_arg1_a76279 *object2)
{
  GenFrame_000cbeb0 frame;
  GenObj_rem_000cbeb0_ptr *entry;
  u32 result;
  u32 result2;
  GenObj_rem_000cbeb0_tmp3 *entry2;
  GenObj_rem_000cbeb0_ptr2 *entry3;
  void *handle;
  float fvalue;
  float fvalue2;
  u32 result3;
  u32 result4;
  u32 result5;
  u32 result6;
  float fvalue3;
  float fvalue4;
  frame.f_34 = 0xffffffff;
  frame.f_38 = 0;
  entry = gen_callee_f33a67_000d6788(GT_LOAD_P(GenObj_rem_000cbeb0_ptr2, object->f_0), object->f_10);
  handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000cbeb0_ptr2, object->f_0)->f_61c);
  result = gen_callee_92e24c_000fa518(GT_LOAD_P(s32, object->f_c));
  result2 = GT_LOAD_FN(GenVfn_000cbeb0_1, GT_LOAD_P(GenVt_000cbeb0_object2, object2->f_0)->f_38)(object2);
  gen_callee_5a5bb4_000f6b84(result, frame.f_68, result2);
  result3 = gen_callee_92e24c_000fa518(GT_LOAD_P(s32, object->f_c));
  result6 = GT_LOAD_FN(GenVfn_000cbeb0_1, GT_LOAD_P(GenVt_000cbeb0_object2, object2->f_0)->f_38)(object2);
  gen_callee_33d48f_fix03ca42_000f6c80(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, entry->f_0_ptr))), frame.f_90, result3, result6);
  gen_callee_93b2d8_000cf90c(gt_fpu_from_bits(entry->f_0), 0, handle, frame.f_80, frame.f_74, 6);
  result4 = gen_callee_92e24c_000fa518(GT_LOAD_P(s32, object->f_c));
  gen_callee_ad30d2_fix720d4d_000f6c80(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, entry->f_0_ptr))), frame.f_88, result4, frame.f_80);
  object->f_14c = GenBitsF32((u32) frame.f_88[0]);
  object->f_148 = GenBitsF32((u32) frame.f_90[0]);
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000cbeb0_2, GT_LOAD_P(GenObj_rem_000cbeb0_ptr2, object->f_0)->f_14c) == 0)
  {
    (void) entry2;
  }
  else
  {
    entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_GenObjNest_000cbeb0_2, GT_LOAD_P(GenObj_rem_000cbeb0_ptr2, object->f_0)->f_14c)->f_40);
    if ((entry3 != 0) && ((entry3 = (void *) GT_LOAD_FN(GenVfn_000cbeb0_4, GT_LOAD_P(GenVt_000cbeb0_ptr2, entry3->f_0)->f_1c)(entry3, object->f_10), entry3 != 0)))
    {
      *((float *) (((void *) object) + 0x150)) = ((GenVfn_000cbeb0_5) (void (*)(void)) GT_LOAD_FN(GenVfn_000cbeb0_4, GT_LOAD_P(GenVt_000cbeb0_ptr2, entry3->f_0)->f_1c))(entry3);
    }
    (void) entry2;
  }
  entry2 = (void *) GT_LOAD_FN(GenVfn_000cbeb0_2, GT_LOAD_P(GenVt_000cbeb0_object2, object2->f_0)->f_3c)(object2);
  fvalue2 = entry2->f_4;
  fvalue = (float) GT_LOAD_FN(GenVfn_000cbeb0_3, GT_LOAD_P(GenVt_000cbeb0_object2, object2->f_0)->f_18)(object2);
  fvalue3 = (float) gen_callee_9f959b_000cede0(GenSubF(fvalue2, fvalue), handle);
  object->f_140 = fvalue3;
  if (fvalue3 < 0.0f)
  {
    object->f_140 = GenNegF(fvalue3);
  }
  object->f_144 = fvalue;
  result5 = gen_callee_92e24c_000fa518(GT_LOAD_P(s32, object->f_c));
  fvalue4 = (float) gen_callee_1ac2cb_fixc961ef_000f7100(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, entry->f_c_ptr))), object->f_158, result5, 0);
  object->f_154 = fvalue4;
  if (fvalue4 < 0.0f)
  {
    object->f_154 = GenBitsF32((u32) 0);
  }
  object->f_158 = GenBitsF32((u32) entry->f_c);
  return;
}
