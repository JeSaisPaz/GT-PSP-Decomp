/* GT PSP EBOOT 0x00142d80 - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

void gen_r3_rows_00142d80(GenObj_r3_rows_arg0_b52abe *value)
{
  GenObj_r3_rows_00142d80_tmp *entry;
  GenObj_r3_rows_00142d80_tmp2 *entry2;
  s32 offset;
  GenObj_r3_rows_00142d80_tmp4 *entry3;
  float fvalue;
  float fvalue2;
  u32 result;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  u32 result2;
  fvalue4 = 1.0f;
  fvalue5 = 0.0f;
  entry3 = GT_LOAD_P(GenObj_r3_rows_00142d80_tmp4, value->f_8);
  offset = value->f_c;
  gen_callee_0015145c(value);
  gen_callee_001532c4(value);
  offset = offset + 0x170;
  result = gt_fpu_bits(gen_callee_00147f60(gt_fpu_from_bits(entry3->f_590), gt_ptr_from_u32((u32)offset), ((void *) entry3) + 0x4d0));
  entry3->f_57c = result;
  result2 = gt_fpu_bits(gen_callee_00147fa0(gt_fpu_from_bits(entry3->f_590), gt_ptr_from_u32((u32)offset), ((void *) entry3) + 0x4d0));
  fvalue3 = entry3->f_6a0;
  fvalue = entry3->f_684;
  entry3->f_580 = result2;
  offset = 0;
  do
  {
    entry = gen_callee2_00151300(value, offset);
    entry2 = gen_callee_00138780(value, offset);
    fvalue2 = entry2->f_1c;
    offset = offset + 1;
    fvalue2 = gt_fpu_add(gt_fpu_add(gt_fpu_mul(gt_fpu_mul(entry2->f_18, fvalue2), entry3->f_1c), gt_fpu_mul(gt_fpu_mul(gt_fpu_neg(entry2->f_20), fvalue2), entry3->f_20)), gt_fpu_mul(gt_fpu_sub(gt_fpu_mul(fvalue2, fvalue2), fvalue4), entry3->f_24));
    entry->f_a0 = fvalue2;
    fvalue5 = gt_fpu_add(fvalue5, gt_fpu_mul(fvalue2, entry->f_54));
  }
  while (offset != 4);
  entry3->f_6ac = gt_fpu_neg(gt_fpu_add(gt_fpu_add(fvalue3, fvalue), fvalue5));
  gen_callee_00142c70(value);
  return;
}

