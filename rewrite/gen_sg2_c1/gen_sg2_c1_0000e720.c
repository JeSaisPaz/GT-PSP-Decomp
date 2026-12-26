/* GT PSP EBOOT 0x0000e720 - leaf helper */
#include "gen_sg2_c1.h"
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

void gen_sg2_c1_0000e720(GenObj_sg2_c1_arg0_7e0f95 *value, s32 value2)
{
  s32 state;
  GenObj_sg2_c1_0000e720_ptr *entry;
  GenObj_sg2_c1_0000e720_tmp2 *entry2;
  GenObj_sg2_c1_0000e720_tmp3 *entry3;
  GenObj_sg2_c1_0000e720_ptr2 *entry4;
  s32 state2;
  entry3 = GT_LOAD_P(GenObj_sg2_c1_0000e720_tmp3, value->f_28);
  if (entry3 == 0)
  {
    return;
  }
  state = gen_callee_0b0e40_001d9c94(entry3);
  entry4 = (void *) (&value->f_210);
  if (state != 0xc)
  {
    entry3->f_e8 = 6;
    gen_callee_10835e_001da054(entry3, 0xc);
    gen_callee_f72089_001da1bc(entry3, 0xc);
    gen_callee_5e9cb1_001d8cd0(entry3, 0xc);
    gen_callee_1d4756_0000a024(0.0f, 1.0f, entry4, entry3, 0, 0x38);
    gen_callee_686d3f_001d7204(entry3, 1, value->f_23c + 0xa0);
    gen_callee_1d4756_0000a024(23.0f, 1.0f, entry4, entry3, 2, 0x38);
    gen_callee_686d3f_001d7204(entry3, 3, value->f_23c + 0xa0);
    gen_callee_1d4756_0000a024(46.0f, 1.0f, entry4, entry3, 4, 0x38);
    gen_callee_686d3f_001d7204(entry3, 5, value->f_23c + 0xa0);
    gen_callee_1d4756_0000a024(0.0f, 1.0f, entry4, entry3, 6, 0x38);
    gen_callee_686d3f_001d7204(entry3, 7, value->f_23c + 0x80);
    gen_callee_1d4756_0000a024(23.0f, 1.0f, entry4, entry3, 8, 0x38);
    gen_callee_686d3f_001d7204(entry3, 9, value->f_23c + 0x80);
    gen_callee_1d4756_0000a024(46.0f, 1.0f, entry4, entry3, 10, 0x38);
    gen_callee_686d3f_001d7204(entry3, 0xb, value->f_23c + 0x80);
  }
  state2 = value2 / 10;
  entry2 = (GenObj_sg2_c1_0000e720_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000e720_ptr, value->f_210)) + (((GenSrem(value2, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000e720_ptr, value->f_210)->f_8) + (-1))) * 0x10)));
  gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry2->f_300), gt_fpu_from_bits(entry2->f_304), gt_fpu_from_bits(entry2->f_308), gt_fpu_from_bits(entry2->f_30c), entry3, 10);
  if (state2 == 0)
  {
    entry = (void *) gen_arru32_004de9f0;
    entry2 = 0;
  }
  else
  {
    entry = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c1_GenObjNest_0000e720_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000e720_ptr, value->f_210)) + (((GenSrem(state2, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000e720_ptr, value->f_210)->f_8) + (-1))) * 0x10))))) + 0x300);
    entry2 = (GenObj_sg2_c1_0000e720_tmp2 *)(__INTPTR_TYPE__) (state2 >> 0x1f);
  }
  gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_0), gt_fpu_from_bits(entry->f_4), gt_fpu_from_bits(entry->f_8_u32), gt_fpu_from_bits(entry->f_c), entry3, 8);
  entry2 = (GenObj_sg2_c1_0000e720_tmp2 *)(__INTPTR_TYPE__) ((s32) (((u8 *)(__INTPTR_TYPE__) ((state2 / 10) + (state2 >> 0x1f))) - ((u8 *) entry2)));
  if (entry2 == 0)
  {
    entry = (void *) gen_arru32_004de9f0;
  }
  else
  {
    entry = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c1_GenObjNest_0000e720_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000e720_ptr, entry4->f_0)) + (((GenSrem((s32)(__INTPTR_TYPE__) entry2, 10) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000e720_ptr, entry4->f_0)->f_8) + (-1))) * 0x10))))) + 0x300);
  }
  gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_0), gt_fpu_from_bits(entry->f_4), gt_fpu_from_bits(entry->f_8_u32), gt_fpu_from_bits(entry->f_c), entry3, 6);
  return;
}
