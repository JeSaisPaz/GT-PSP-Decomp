/* GT PSP EBOOT 0x000b1670 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000b1670_op(float fvalue, GenObj_rem_arg1_87d0bd *object2, GenObj_rem_arg2_ad000e *object3)
{
  GenFrame_000b1670 frame;
  u32 word;
  s16 word2;
  GenObj_rem_000b1670_tmp2 *entry;
  s32 offset;
  s32 prev_idx;
  u32 loop_cnt;
  GenObj_rem_000b1670_ptr *entry2;
  GenObj_rem_000b1670_ptr2 *entry3;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  float fvalue13;
  u32 word3;
  s16 result;
  s16 result2;
  float fvalue14;
  object2->f_0 = object2->f_0 & 0xfffffffe;
  entry = (void *) GT_LOAD_FN(GenVfn_000b1670_1, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_18)(object3, 6, fvalue);
  if (entry == 0)
  {
    return;
  }
  gen_callee_ed44f2_000c10b8(frame.f_d8, object3, 6);
  word = object2->f_70_u32;
  fvalue2 = GT_LOAD_FN(GenVfn_000b1670_2, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_14)(object3);
  offset = gen_callee_4f7fdf_000c10d4(fvalue, fvalue2, frame.f_d8, (s32) ((s16) word));
  prev_idx = offset - 1;
  if (prev_idx < 0)
  {
    prev_idx = frame.f_d8[0] - 1;
  }
  frame.f_70 = (s32) ((s16) object2->f_70_u32);
  object2->f_70 = (s16) offset;
  entry2 = gen_callee_b991ae_000c10c4(frame.f_d8, prev_idx);
  entry = gen_callee_b991ae_000c10c4(frame.f_d8, offset);
  fvalue7 = entry2->f_14;
  fvalue9 = entry->f_14;
  fvalue3 = (float) GT_LOAD_FN(GenVfn_000b1670_2, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_14)(object3);
  fvalue7 = GenAbsF(GenSubF(fvalue9, fvalue7));
  if (GenMulF(fvalue3, 0.5f) < fvalue7)
  {
    fvalue7 = GenSubF(fvalue3, fvalue7);
  }
  fvalue3 = entry2->f_14;
  fvalue9 = (float) GT_LOAD_FN(GenVfn_000b1670_2, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_14)(object3);
  fvalue3 = GenAbsF(GenSubF(fvalue, fvalue3));
  if (GenMulF(fvalue9, 0.5f) < fvalue3)
  {
    fvalue3 = GenSubF(fvalue9, fvalue3);
  }
  fvalue9 = 0.0f;
  if ((fvalue3 <= fvalue7) && (0.0f < fvalue7))
  {
    fvalue9 = GenDivF(fvalue3, fvalue7);
  }
  if (entry2->f_0 == '\0')
  {
    fvalue3 = entry2->f_8;
    fvalue7 = entry->f_8;
    fvalue12 = GenSubF(entry->f_4, entry2->f_4);
    object2->f_4 = GenAddF(entry2->f_4, GenMulF(fvalue9, fvalue12));
    object2->f_c = GenNegF(GenAddF(GenMulF(fvalue9, GenSubF(fvalue7, fvalue3)), entry2->f_8));
    fvalue3 = (float) gen_callee_94cd5f_00346430(GenNegF(fvalue12), GenSubF(fvalue7, fvalue3));
    object2->f_0 = object2->f_0 | 1;
  }
  else
  {
    fvalue7 = 0.0f;
    fvalue12 = GenSubF(fvalue, entry2->f_14);
    if (fvalue12 < 0.0f)
    {
      fvalue3 = (float) GT_LOAD_FN(GenVfn_000b1670_2, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_14)(object3);
      fvalue12 = GenAddF(fvalue12, fvalue3);
      fvalue3 = entry2->f_24;
    }
    else
    {
      fvalue3 = entry2->f_24;
    }
    fvalue10 = entry2->f_18;
    gen_callee_cacfcc_003458ac(fvalue3, &frame.f_e0, &frame.f_dc);
    fvalue13 = GenSubF(entry2->f_8, GenMulF(fvalue10, frame.f_e0));
    fvalue11 = GenSubF(entry2->f_4, GenMulF(fvalue10, frame.f_dc));
    fvalue4 = (float) gen_callee_4ddb84_00346430(GenSubF(fvalue11, entry2->f_4), GenSubF(entry2->f_8, fvalue13));
    fvalue5 = (float) gen_callee_4ddb84_00346430(GenSubF(fvalue11, entry->f_4), GenSubF(entry->f_8, fvalue13));
    if (fvalue7 < fvalue10)
    {
      if (fvalue5 < fvalue4)
      {
        fvalue5 = GenAddF(fvalue5, 6.2831855f);
        goto label_1;
      }
      fvalue5 = GenSubF(fvalue5, fvalue4);
    }
    else
      if (fvalue4 < fvalue5)
    {
      fvalue4 = GenAddF(fvalue4, 6.2831855f);
      label_1:
      fvalue5 = GenSubF(fvalue5, fvalue4);

    }
    else
    {
      fvalue5 = GenSubF(fvalue5, fvalue4);
    }
    fvalue8 = GenAbsF(fvalue10);
    fvalue4 = GenAddF(fvalue4, GenMulF(fvalue9, fvalue5));
    fvalue7 = (float) gen_callee_e756db_00345cc8(fvalue4);
    object2->f_4 = GenSubF(fvalue11, GenMulF(fvalue7, fvalue8));
    fvalue7 = (float) gen_callee_b010c3_003459b8(fvalue4);
    object2->f_c = GenNegF(GenAddF(fvalue13, GenMulF(fvalue7, fvalue8)));
    if (fvalue10 != 0.0f)
    {
      fvalue3 = GenAddF(fvalue3, GenDivF(fvalue12, fvalue10));
    }
  }
  if (6.2831855f < fvalue3)
  {
    fvalue3 = GenSubF(fvalue3, 6.2831855f);
  }
  else
    if (fvalue3 < (-6.2831855f))
  {
    fvalue3 = GenAddF(fvalue3, 6.2831855f);
  }
  object2->f_10 = gt_fpu_bits(fvalue3);
  entry3 = (void *) GT_LOAD_FN(GenVfn_000b1670_3, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_1c)(object3);
  if (entry3 == 0)
  {
    return;
  }
  entry = 0;
  if (offset == frame.f_70)
  {
    return;
  }
  if (frame.f_d8[0] < 1)
  {
    entry = (void *) GT_LOAD_P(GenVt_000b1670_object3, object3->f_0);
  }
  else
  {
    loop_cnt = 0;
    do
    {
      if (offset == frame.f_d8[0])
      {
        offset = 0;
      }
      entry2 = gen_callee_b991ae_000c10c4(frame.f_d8, offset);
      loop_cnt = loop_cnt + 1;
      object2->f_14 = entry2->f_4_u32;
      object2->f_1c = gt_fpu_bits(GenNegF(entry2->f_8));
      offset = offset + 1;
    }
    while ((entry2->f_0 == '\0') && (((u32) frame.f_d8[0]) != loop_cnt));
    entry = (void *) GT_LOAD_P(GenVt_000b1670_object3, object3->f_0);
  }
  frame.f_c8 = 1;
  frame.f_c4 = 0;
  frame.f_b4 = 0;
  frame.f_b8 = fvalue;
  entry = (void *) GT_LOAD_FN(GenVfn_000b1670_1, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_18)(object3, 9, 0.0f);
  fvalue2 = GenBitsF32((u32) 9);
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_FN(GenVfn_000b1670_1, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_18)(object3, 2, 0.0f);
    if (entry == 0)
    {
      entry = (void *) GT_LOAD_P(GenVt_000b1670_object3, object3->f_0);
      goto label_2;
    }
    object2->f_20 = GenBitsF32((u32) 0x3f800000);
    fvalue2 = GenBitsF32((u32) 2);
  }
  else
  {
    object2->f_20 = GenBitsF32((u32) 0);
  }
  gen_callee_ed44f2_000c10b8(frame.f_d0, object3, gt_fpu_bits(fvalue2));
  word2 = object2->f_72;
  fvalue6 = GT_LOAD_FN(GenVfn_000b1670_2, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_14)(object3);
  result = gen_callee_246b8a_000c10d4(fvalue, fvalue6, frame.f_d0, (s32) word2);
  frame.f_bc = (s32) result;
  object2->f_72 = result;
  frame.f_c0 = fvalue2;
  entry = (void *) GT_LOAD_FN(GenVfn_000b1670_4, GT_LOAD_P(GenVt_000b1670_ptr2, entry3->f_0)->f_8)(entry3, object3, &frame.f_c8);
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_P(GenVt_000b1670_object3, object3->f_0);
  }
  else
  {
    frame.f_98 = GenNegF(frame.f_9c);
    fvalue7 = GenSubF(frame.f_98, (float) object2->f_c);
    fvalue3 = GenSubF(frame.f_a0, (float) object2->f_4);
    gen_callee_b50303_003458ac(gt_fpu_from_bits(object2->f_10), &frame.f_dc, &frame.f_e0);
    if (0.0f < GenSubF(GenMulF(fvalue7, frame.f_dc), GenMulF(frame.f_e0, fvalue3)))
    {
      fvalue9 = (float) object2->f_20;
      fvalue3 = (float) gen_callee_077832_00345d7c(GenAddF(GenMulF(fvalue3, fvalue3), GenMulF(fvalue7, fvalue7)));
      object2->f_20 = GenAddF(fvalue9, fvalue3);
    }
    entry = (void *) GT_LOAD_P(GenVt_000b1670_object3, object3->f_0);
  }
  label_2:
  entry = (void *) GT_LOAD_FN(GenVfn_000b1670_1, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_18)(object3, 8, 0.0f);

  fvalue2 = GenBitsF32((u32) 8);
  if (entry == 0)
  {
    entry = (void *) GT_LOAD_FN(GenVfn_000b1670_1, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_18)(object3, 1, 0.0f);
    fvalue2 = GenBitsF32((u32) 1);
    if (entry == 0)
    {
      return;
    }
    object2->f_24 = GenBitsF32((u32) 0x3f800000);
  }
  else
  {
    object2->f_24 = GenBitsF32((u32) 0);
  }
  gen_callee_ed44f2_000c10b8(frame.f_d0, object3, gt_fpu_bits(fvalue2));
  word3 = object2->f_74;
  fvalue14 = GT_LOAD_FN(GenVfn_000b1670_2, GT_LOAD_P(GenVt_000b1670_object3, object3->f_0)->f_14)(object3);
  result2 = gen_callee_246b8a_000c10d4(fvalue, fvalue14, frame.f_d0, (s32) ((s16) word3));
  frame.f_bc = (s32) result2;
  object2->f_74 = result2;
  frame.f_c0 = fvalue2;
  entry = (void *) GT_LOAD_FN(GenVfn_000b1670_4, GT_LOAD_P(GenVt_000b1670_ptr2, entry3->f_0)->f_8)(entry3, object3, &frame.f_c8);
  if (entry != 0)
  {
    frame.f_98 = GenNegF(frame.f_9c);
    fvalue3 = GenSubF(frame.f_a0, (float) object2->f_4);
    fvalue7 = GenSubF(frame.f_98, (float) object2->f_c);
    gen_callee_b50303_003458ac(gt_fpu_from_bits(object2->f_10), &frame.f_e0, &frame.f_dc);
    if (GenSubF(GenMulF(fvalue7, frame.f_e0), GenMulF(frame.f_dc, fvalue3)) < 0.0f)
    {
      fvalue9 = (float) object2->f_24;
      fvalue3 = (float) gen_callee_077832_00345d7c(GenAddF(GenMulF(fvalue3, fvalue3), GenMulF(fvalue7, fvalue7)));
      object2->f_24 = GenAddF(fvalue9, fvalue3);
    }
  }
  return;
}
