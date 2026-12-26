/* GT PSP EBOOT 0x000bf118 - leaf helper */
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

float r2_rem_000bf118_op(u32 value, GenObj_rem_arg1_648477 *object2, float *object3)
{
  GenFrame_000bf118 frame;
  u32 result;
  u32 result2;
  float *handle;
  GenObj_rem_000bf118_tmp3 *entry;
  u32 state;
  float fvalue;
  GenObj_rem_000bf118_ptr *entry2;
  u32 result3;
  GenObj_rem_000bf118_tmp7 *entry3;
  GenObj_rem_000bf118_tmp8 *handle2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  s32 result4;
  GenObj_rem_000bf118_node *node;
  GenObj_rem_000bf118_node *state2;
  u32 param7;
  void *node_p;
  s32 seg_i;
  (void) value;
  entry3 = GT_LOAD_P(GenObj_rem_000bf118_tmp7, object2->f_24);
  entry2 = GT_LOAD_P(GenObj_rem_000bf118_ptr, object2->f_1c);
  handle2 = GT_LOAD_P(GenObj_rem_000bf118_tmp8, object2->f_18);
  if (((((entry3 == 0) || (entry2 == 0)) || (handle2 == 0)) || ((entry = GT_LOAD_P(GenObj_rem_000bf118_tmp3, object2->f_4), (entry == 0) || (GT_LOAD_P(GenObj_rem_GenObjNest_000bf118_1, object2->f_8) == 0)))) || (object2->f_c == 0))
  {
    fvalue3 = 0.0f;
    fvalue5 = fvalue3;
    goto label_1;
  }
  fvalue3 = GT_LOAD_P(GenObj_rem_GenObjNest_000bf118_1, object2->f_8)->f_6c4;
  if ((entry3->f_f != '\0') || (entry3->f_6d != '\0'))
  {
    fvalue5 = entry->f_1360;
    goto label_1;
  }
  if (entry3->f_a5 != '\0')
  {
    fvalue5 = entry->f_1360;
    goto label_1;
  }
  fvalue5 = entry3->f_18;
  if (((u8) (entry3->f_12 - 3U)) < 2)
  {
    gen_callee_ed44f2_000c10b8(frame.f_60, entry2, entry3->f_10);
    state = (u32) entry3->f_11;
    if (frame.f_60[0] == state)
    {
      state = 0;
    }
    result = gen_callee_7748a1_000c1324(frame.f_60, state);
    state2 = (GenObj_rem_000bf118_node *)(void *) gen_callee_81e002_000c10c4(frame.f_60, result);
    fvalue4 = GenSubF(state2->f_4, GT_LOAD_P(GenObj_rem_GenObjNest_000bf118_1, object2->f_8)->f_10);
    state2 = (GenObj_rem_000bf118_node *)(void *) gen_callee_81e002_000c10c4(frame.f_60, result);
    fvalue5 = GenSubF(state2->f_8, GT_LOAD_P(GenObj_rem_GenObjNest_000bf118_1, object2->f_8)->f_14);
    fvalue5 = (float) gen_callee_077832_00345d7c(GenAddF(GenMulF(fvalue4, fvalue4), GenMulF(fvalue5, fvalue5)));
    fvalue4 = entry3->f_1c;
    if (0.0f < fvalue5)
    {
      fvalue9 = 0.0f;
      fvalue8 = 2.777778f;
      fvalue7 = fvalue4;
      do
      {
        node_p = gen_callee_81e002_000c10c4(frame.f_60, result);
        fvalue6 = GenAddF(fvalue7, fvalue8);
        result3 = object2->f_14;
        result4 = gen_callee_1277c9_000ada0c(object2->f_0);
        param7 = 1;
        if ((result4 != 2) && ((param7 = 2, result4 != 3)))
        {
          param7 = 0;
        }
        fvalue = gen_callee_p_000b9288(fvalue6, fvalue7, node_p, &object2->f_4, handle2, result3, param7);
        node_p = gen_callee_81e002_000c10c4(frame.f_60, result);
        fvalue2 = (float) gen_callee_p_000b923c(fvalue, node_p);
        if (fvalue5 <= fvalue2)
        {
          if (0.0f < fvalue2)
          {
            fvalue6 = GenAddF(fvalue7, GenDivF(GenMulF(fvalue5, 2.777778f), fvalue2));
          }
          goto label_2;
        }
        fvalue5 = GenSubF(fvalue5, fvalue2);
        fvalue7 = fvalue6;
      }
      while (fvalue9 < fvalue5);
      fvalue6 = fvalue4;
    }
    else
    {
      fvalue6 = fvalue4;
    }
    label_2:
    fvalue5 = entry3->f_18;

    if (fvalue6 <= fvalue5)
    {
      fvalue5 = fvalue6;
    }
    goto label_1;
  }
  if (entry3->f_1c <= fvalue5)
    goto label_1;
  gen_callee_ed44f2_000c10b8(frame.f_60, entry2, entry3->f_10);
  state = (u32) entry3->f_11;
  if (frame.f_60[0] == state)
  {
    state = 0;
  }
  result = gen_callee_7748a1_000c1324(frame.f_60, state);
  node = (GenObj_rem_000bf118_node *)(void *) gen_callee_81e002_000c10c4(frame.f_60, result);
  fvalue4 = node->f_14;
  seg_i = ((s32) entry3->f_11) - 1;
  if (seg_i < 0)
  {
    seg_i = seg_i + frame.f_60[0];
  }
  result = gen_callee_s_000c12a0(frame.f_60, seg_i);
  node = (GenObj_rem_000bf118_node *)(void *) gen_callee_81e002_000c10c4(frame.f_60, result);
  fvalue7 = node->f_14;
  if (fvalue4 < fvalue7)
  {
    fvalue8 = (float) GT_LOAD_FN(GenVfn_000bf118_1, GT_LOAD_P(GenVt_000bf118_ptr, entry2->f_0)->f_14)(entry2);
    fvalue4 = GenAddF(fvalue4, fvalue8);
  }
  if ((fvalue4 <= fvalue7) || ((handle = gen_callee_6e8e86_000db13c(object2->f_c, object2->f_10), (*handle) < fvalue7)))
    goto label_1;
  handle = gen_callee_6e8e86_000db13c(object2->f_c, object2->f_10);
  fvalue8 = 0.3f;
  fvalue4 = GenDivF(GenSubF(*handle, fvalue7), GenSubF(fvalue4, fvalue7));
  if (fvalue4 <= 1.0f)
  {
    fvalue8 = 0.0f;
    if (0.7f <= fvalue4)
    {
      fvalue8 = GenSubF(fvalue4, 0.7f);
      goto label_3;
    }
  }
  else
  {
    label_3:
    fvalue8 = GenDivF(fvalue8, 0.3f);

  }
  fvalue5 = GenAddF(fvalue5, GenMulF(fvalue8, GenSubF(entry3->f_1c, entry3->f_18)));
  label_1:
  if (object3 != 0)
  {
    *object3 = GenSubF(fvalue3, fvalue5);
  }

  return fvalue5;
}
