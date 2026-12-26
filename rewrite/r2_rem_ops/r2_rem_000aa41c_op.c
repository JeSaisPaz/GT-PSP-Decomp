/* GT PSP EBOOT 0x000aa41c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000aa41c_op(GenObj_rem_arg0_b387c2 *value, GenObj_rem_arg1_ca8922 *value2)
{
  GenFrame_000aa41c frame;
  GenObj_rem_000aa41c_tmp *entry;
  void *handle;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue5 = 1.0f;
  GT_STORE_P(frame.f_4c , ((void *) (((void *) value2) + (value->f_3d0 * 0x44))) + 0x60);
  gen_callee_1f0468_00363c24(value->f_14, &frame.f_d0, &frame.f_cc);
  gen_callee_1f0468_00363c24(value2->f_14, &frame.f_c8, &frame.f_c4);
  entry = GT_LOAD_P(GenObj_rem_000aa41c_tmp, frame.f_4c);
  frame.f_74 = GenNegF(frame.f_c8);
  frame.f_84 = GenNegF(frame.f_d0);
  handle = ((void *) GT_LOAD_P(GenObj_rem_000aa41c_tmp, frame.f_4c)) + 4;
  GT_STORE_P(frame.f_50 , (void *) (&value->f_3f0));
  frame.f_80 = frame.f_cc;
  frame.f_8c = frame.f_cc;
  frame.f_78 = frame.f_c8;
  frame.f_70 = frame.f_c4;
  frame.f_7c = frame.f_c4;
  frame.f_88 = frame.f_d0;
  gen_callee_b8b81d_000a8fd8(value, &frame.f_b0, &frame.f_8c, &frame.f_7c, value2);
  gen_callee_655d28_000a8ba0(value, &frame.f_8c, &frame.f_7c, value2);
  gen_callee_48050a_003490c8(&frame.f_8c);
  gen_callee_48050a_003490c8(&frame.f_7c);
  GT_STORE_P(entry->f_40_ptr1 , value);
  entry->f_24 = entry->f_24 | 2;
  entry->f_44 = value->f_3cc;
  frame.f_b4 = frame.f_ac;
  frame.f_b8 = frame.f_b0;
  gen_callee_fbcaa0_00346560(GenDivF(fvalue5, value->f_42c), &frame.f_b8);
  gen_callee_d2f31f_00346c0c(((void *) value) + 0x3c, ((void *) value) + 0x3c, &frame.f_b8);
  gen_callee_3f9070_00346d90(frame.f_a8, &frame.f_8c, &frame.f_b0);
  fvalue6 = value->f_48;
  fvalue = (float) gen_callee_9c9806_00346bec(GT_LOAD_P(GenObj_rem_GenObjNest_000aa41c_1, frame.f_50), frame.f_a8);
  fvalue4 = value2->f_42c;
  frame.f_c0 = frame.f_b0;
  frame.f_bc = frame.f_ac;
  value->f_48 = GenAddF(fvalue6, GenMulF(fvalue, GenDivF(fvalue5, value->f_430)));
  gen_callee_fbcaa0_00346560(GenDivF(fvalue5, fvalue4), &frame.f_c0);
  gen_callee_d696bb_00346c30(((void *) value2) + 0x3c, ((void *) value2) + 0x3c, &frame.f_c0);
  gen_callee_3f9070_00346d90(frame.f_a0, &frame.f_7c, &frame.f_b0);
  fvalue4 = value2->f_48;
  fvalue = (float) gen_callee_fbeb3b_00346bec(handle, frame.f_a0);
  entry = (void *) GT_LOAD_P(void, value->f_3fc_ptr);
  value2->f_48 = GenAddF(fvalue4, GenMulF(fvalue, GenDivF(-1.0f, value2->f_430)));
  if (entry != 0)
  {
    fvalue = (float) gen_callee_ca09c4_00346bcc(&frame.f_b0, &frame.f_b0);
    value->f_418 = fvalue;
    if (3e+07f < fvalue)
    {
      frame.f_98 = value->f_3f0;
      frame.f_90 = GenNegF(GT_LOAD_P(GenObj_rem_GenObjNest_000aa41c_1, frame.f_50)->f_4);
      frame.f_94 = 0.0f;
      fvalue2 = gen_callee_561a34_00152200(value->f_3fc, 0.0f);
      fvalue3 = gen_callee_d3279e_001522d0(0, value->f_3fc);
      fvalue = (float) gen_callee_6329a8_00152268(0, value->f_3fc);
      gen_callee_fb1fdb_00348bdc(fvalue2, fvalue3, GenNegF(fvalue), frame.f_6c);
      gen_callee_ceaacf_00347aa8(frame.f_6c, &frame.f_98);
      fvalue4 = GenAddF(frame.f_94, value->f_24);
      value->f_400 = GenAddF(frame.f_98, value->f_1c);
      fvalue = (float) gen_callee_a13b4b_001512e8(value->f_3fc);
      value->f_404 = GenAddF(fvalue4, GenMulF(fvalue, 0.3f));
      value->f_408 = GenSubF(frame.f_90, value->f_20);
      fvalue2 = GenBitsF32((u32) GT_LOAD_P(GenObj_rem_000aa41c_tmp, frame.f_4c)->f_10);
      value->f_40c = GenNegF(GT_LOAD_P(GenObj_rem_000aa41c_tmp, frame.f_4c)->f_c);
      value->f_414 = fvalue2;
      value->f_410 = 0;
      value->f_43f = 1;
    }
  }
  fvalue = (float) gen_callee_feadbb_00346708(&frame.f_b0);
  return GenSqrtF(fvalue);
}
