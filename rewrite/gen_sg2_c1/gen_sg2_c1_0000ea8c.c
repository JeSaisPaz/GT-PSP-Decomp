/* GT PSP EBOOT 0x0000ea8c - leaf helper */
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

void gen_sg2_c1_0000ea8c(GenObj_sg2_c1_arg0_8e968f *value, s32 value2, s32 value3, s32 value4, s32 value5)
{
  GenFrame_0000ea8c frame;
  GenObj_sg2_c1_0000ea8c_tmp *entry;
  GenObj_sg2_c1_0000ea8c_tmp2 *entry2;
  GenObj_sg2_c1_0000ea8c_ptr *entry3;
  entry2 = GT_LOAD_P(GenObj_sg2_c1_0000ea8c_tmp2, value->f_48);
  if (entry2 != 0)
  {
    entry = gen_callee_882db4_001d9c94(entry2);
    entry3 = (void *) (&value->f_21c);
    if (entry != ((void *) 4))
    {
      entry2->f_e8 = 6;
      gen_callee_5e9cb1_001d8cd0(entry2, 4);
      gen_callee_10835e_001da054(entry2, 4);
      gen_callee_f72089_001da1bc(entry2, 4);
      gen_callee_1d4756_0000a024(7.0f, 8.0f, entry3, entry2, 0, 0x30);
      gen_callee_686d3f_001d7204(entry2, 1, value->f_23c + 0x40);
      gen_callee_1d4756_0000a024(31.0f, 8.0f, entry3, entry2, 2, 0x30);
      gen_callee_686d3f_001d7204(entry2, 3, value->f_23c + 0x20);
    }
    gen_callee_8a5fd9_0016018c(frame.f_40, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, value->f_23c_ptr)) + 0x40));
    if (value4 < 0)
    {
      frame.f_34 = 0.0f;
    }
    else
    {
      if (value5 == 0)
      {
        entry = GT_LOAD_P(GenObj_sg2_c1_0000ea8c_tmp, value->f_21c);
      }
      else
      {
        frame.f_34 = GenDivF((float) ((value->f_10 & 0xf) << 4), 255.0f);
        entry = GT_LOAD_P(GenObj_sg2_c1_0000ea8c_tmp, value->f_21c);
      }
      entry = ((void *) entry) + ((value4 - (gt_fpu_trunc_w(entry->f_8) + (-1))) * 0x10);
      gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), entry2, 0);
    }
    gen_callee_2a49df_001d7204(entry2, 1, frame.f_40);
    entry = (GenObj_sg2_c1_0000ea8c_tmp *) 0xb;
    if (((value2 != 0x4e) && ((entry = (GenObj_sg2_c1_0000ea8c_tmp *) 0xc, value2 != 0x52))) && ((entry = (GenObj_sg2_c1_0000ea8c_tmp *)(__INTPTR_TYPE__) (value2 + (-0x30)), value2 == 0x44)))
    {
      entry = (GenObj_sg2_c1_0000ea8c_tmp *) 10;
    }
    gen_callee_a8a286_001601c4(frame.f_40, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, value->f_23c_ptr)) + 0x20));
    frame.f_34 = 1.0f;
    if (value3 == 0)
    {
      frame.f_34 = 0.5f;
    }
    entry = (GenObj_sg2_c1_0000ea8c_tmp *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_0000ea8c_tmp, entry3->f_0)) + ((((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry)) - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_c1_0000ea8c_tmp, entry3->f_0)->f_8) + (-1)))) * 0x10)));
    gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), entry2, 2);
    gen_callee_2a49df_001d7204(entry2, 3, frame.f_40);
  }
  return;
}
