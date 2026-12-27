/* GT PSP EBOOT 0x00054298 - leaf helper */
#include "gen_sg2_b2.h"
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

void *gen_sg2_b2_00054298(void *value, u32 value2)
{
  GenFrame_00054298 frame;
  s32 *handle;
  void *handle2;
  GenObj_sg2_b2_00054298_ptr2 *entry;
  u32 result;
  GenFp_00054298_ptr3 word2;
  GenVt_00054298_tmp3 *entry2;
  u32 result2;
  handle2 = gen_callee_459f3a_000506f0(value2);
  gen_callee_7bbc93_0027d3f4(&frame.f_44);
  handle = (void *) GT_LOAD_P(GenObj_sg2_b2_00054298_obj1, frame.f_44);
  if (GT_LOAD_P(GenObj_sg2_b2_00054298_obj1, frame.f_44) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_arru8_0049a554);
  }
  entry2 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b2_00054298_obj1, frame.f_44)))[0]);
  word2 = GT_LOAD_FN(GenFp_00054298_ptr3, entry2->f_a0);
  gen_callee_7fecae_00265b3c(frame.f_58, gen_str_0049a55c);
  entry = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_d357c2_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
  gen_callee_e3e06e_0026572c(((void *) entry) + 0x14, frame.f_58);
  GT_STORE_P(frame.f_54 , entry);
  gen_callee_062420_00272ab4(frame.f_48, &frame.f_54);
  gen_callee_00f46b_00265d68(frame.f_58);
  result = gen_callee_112adf_000a347c(handle2);
  gen_callee_be5e01_00281b1c(frame.f_4c, result);
  (*word2)(handle, frame.f_48, frame.f_4c);
  gen_callee_3403e7_002579ec(frame.f_4c);
  gen_callee_3403e7_002579ec(frame.f_48);
  result2 = gen_callee_97c4b2_000a2c78();
  gen_callee_ea40ef_002910d0(frame.f_40, 0, result2, 0x10);
  gen_callee_1cf6d3_fix3b7354_000a2f74(handle2, GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00054298_1, frame.f_40[0])->f_14);
#if !GT_GUEST_LAYOUT
  {
    /* Read as no car and still none: saved as it was (runtime/mod/tables/garage_park.hpp). */
    void *blob = gt_ptr_from_u32(GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00054298_1, frame.f_40[0])->f_14);
    u32 gt_native_garage(u32 op, const void *object, const void *in, u32 in_size, const void *vacant, void *out);
    gt_native_garage(4, handle2, blob, 0x4c0, 0, blob);
  }
#endif
  if (GT_LOAD_P(GenObj_sg2_b2_00054298_obj1, frame.f_44) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_arru8_0049a554);
  }
  entry2 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b2_00054298_obj1, frame.f_44)))[0]);
  word2 = GT_LOAD_FN(GenFp_00054298_ptr3, entry2->f_a0);
  gen_callee_dbfa2e_00265b3c(frame.f_60, gen_arrs8_0049a564);
  entry = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_d357c2_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
  gen_callee_e3e06e_0026572c(((void *) entry) + 0x14, frame.f_60);
  GT_STORE_P(frame.f_5c , entry);
  gen_callee_062420_00272ab4(frame.f_50, &frame.f_5c);
  gen_callee_00f46b_00265d68(frame.f_60);
  (*word2)(GT_LOAD_P(GenObj_sg2_b2_00054298_obj1, frame.f_44), frame.f_50, frame.f_40);
  gen_callee_3403e7_002579ec(frame.f_50);
  gen_callee_fdebd6_00272abc(value, &frame.f_44);
  gen_callee_3403e7_002579ec(frame.f_40);
  gen_callee_3403e7_002579ec(&frame.f_44);
  return value;
}
