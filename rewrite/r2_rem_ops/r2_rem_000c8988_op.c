/* GT PSP EBOOT 0x000c8988 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u64 r2_rem_000c8988_op(float value_f, float fvalue2, GenObj_rem_arg2_763828 *value3, s32 value4, u32 value5, s32 value6, u32 value7, u32 value8, GenObj_rem_arg8_bc19d8 *object9)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_000c8988 frame;
  GenObj_rem_000c8988_ptr *entry;
  GenObj_rem_000c8988_tmp *entry2;
  GenObj_rem_000c8988_tmp2 *entry3;
  u32 word;
  u32 word2;
  float fvalue;
  float fvalue3;
  frame.f_a4 = 2;
  if (value4 != 4)
  {
    frame.f_a4 = 0;
  }
  fvalue3 = 1.0f;
  fvalue2 = GenAddF(fvalue2, 1.0f);
  frame.f_a8 = 3;
  frame.f_94 = 0;
  frame.f_a0 = value4;
  frame.f_9c = value5;
  frame.f_98 = value;
  entry = (void *) GT_LOAD_FN(GenVfn_000c8988_1, GT_LOAD_P(GenVt_000c8988_obj1, ((GenObj_rem_000c8988_obj1 *) GT_LOAD_P(void, value3->f_63c_ptr))->f_0)->f_1c)(GT_LOAD_P(void, value3->f_63c_ptr));
  GT_LOAD_FN(GenVfn_000c8988_2, GT_LOAD_P(GenVt_000c8988_ptr, entry->f_0)->f_8)(entry, value3->f_63c, &frame.f_a8);
  fvalue = GenNegF(frame.f_7c);
  gen_callee_6af675_001505bc(&frame.f_e0);
  entry2 = ((void *) (((void *) value3) + (value6 * 0x28))) + 0x30;
  entry3 = ((void *) value3) + (value6 * 0x28);
  frame.f_b4 = '\x01';
  frame.f_e0 = frame.f_80;
  entry2->f_8 = frame.f_80;
  entry2->f_10 = fvalue;
  entry3->f_58 = value;
  frame.f_dc = fvalue2;
  frame.f_d8 = fvalue;
  frame.f_b0 = value7;
  frame.f_ac = value8;
  if (object9 != 0)
  {
    GT_LOAD_FN(GenVfn_000c8988_3, GT_LOAD_P(GenVt_000c8988_object9, object9->f_0)->f_18)(object9, &frame.f_e0);
  }
  word2 = frame.f_ac;
  word = frame.f_b0;
  if (frame.f_b4 == '\0')
  {
    entry2->f_c = frame.f_d4;
    entry3->f_50 = frame.f_b0;
    entry3->f_54 = frame.f_ac;
    entry2->f_14 = frame.f_c8;
    entry2->f_18 = GenBitsF32((u32) frame.f_c4);
    entry2->f_1c = frame.f_c0;
    fvalue = (float) gen_callee_5996a8_00346720(&entry2->f_14);
    gen_callee_5bf273_003465e8(GenDivF(fvalue3, GenSqrtF(fvalue)), &entry2->f_14);
  }
  else
  {
    entry2->f_c = frame.f_78;
    entry3->f_50 = value7;
    entry3->f_54 = value8;
    entry2->f_14 = 0;
    entry2->f_18 = fvalue3;
    entry2->f_1c = 0;
    word = value7;
    word2 = value8;
  }
  value3 = ((void *) (((void *) value3) + (value6 * 0x28))) + 0x30;
  frame.f_f0 = value3->f_14;
  frame.f_ec = value3->f_18;
  frame.f_e8 = value3->f_1c;
  gen_callee_5bf273_003465e8(GenBitsF32((u32) 0x3d23d70a), &frame.f_f0);
  gen_callee_8497d6_00346a34(&entry2->f_8, ((void *) entry2) + 8, &frame.f_f0);
  return (((u64) word2) << 32) | ((u32) word);
}
