/* GT PSP EBOOT 0x0000c2a8 - leaf helper */
#include "gen_sg2_chunk1.h"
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

void gen_sg2_chunk1_0000c2a8(GenObj_sg2_chunk1_arg0_fda606 *value, s32 value2)
{
  GenObj_sg2_chunk1_0000c2a8_tmp *entry;
  GenObj_sg2_chunk1_0000c2a8_fval *entry2;
  GenObj_sg2_chunk1_0000c2a8_tmp2 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  s32 state;
  entry3 = GT_LOAD_P(GenObj_sg2_chunk1_0000c2a8_tmp2, value->f_94);
  if (entry3 == 0)
  {
    return;
  }
  state = gen_callee_0b0e40_001d9c94(entry3);
  if (state != 2)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_chunk1_0000c2a8_tmp, value->f_214);
    fvalue2 = entry2->f_4;
    fvalue = entry2->f_0;
    fvalue3 = GenBitsF32((u32) ((u32 *) entry2)[((2 - gt_fpu_trunc_w(entry2->f_8)) * 4) + 0xc3]);
    fvalue4 = GenBitsF32((u32) ((u32 *) entry2)[((2 - gt_fpu_trunc_w(entry2->f_8)) * 4) + 0xc2]);
    entry3->f_e8 = 6;
    fvalue3 = GenMulF(fvalue3, fvalue2);
    gen_callee_10835e_001da054(entry3, 2);
    gen_callee_f72089_001da1bc(entry3, 2);
    gen_callee_b8a0c3_001d6ea0(0, 0, GenMulF(fvalue4, fvalue), fvalue3, entry3, 0);
  }
  entry = (GenObj_sg2_chunk1_0000c2a8_tmp *) (((u8 *) GT_LOAD_P(GenObj_sg2_chunk1_0000c2a8_tmp, value->f_214)) + (((value2 - (gt_fpu_trunc_w(GT_LOAD_P(GenObj_sg2_chunk1_0000c2a8_tmp, value->f_214)->f_8) + (-1))) * 0x10)));
  gen_callee_6afd0a_001d7078(gt_fpu_from_bits(entry->f_300), gt_fpu_from_bits(entry->f_304), gt_fpu_from_bits(entry->f_308), gt_fpu_from_bits(entry->f_30c), entry3, 0);
  return;
}
