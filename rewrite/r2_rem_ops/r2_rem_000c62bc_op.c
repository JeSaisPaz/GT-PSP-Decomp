/* GT PSP EBOOT 0x000c62bc - leaf helper */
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

u64 r2_rem_000c62bc_op(float value_f, float value2_f, GenObj_rem_arg2_929831 *value3, s32 value4, u32 value5, u32 value6, GenObj_rem_arg6_5f8e73 *object7, GenObj_rem_arg6_5f8e73 *object8)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value2 = gt_fpu_bits(value2_f);
  GenFrame_000c62bc frame;
  u8 word;
  s32 offset;
  GenObj_rem_000c62bc_ptr *entry;
  float fvalue;
  frame.f_a4 = 2;
  if (value4 != 4)
  {
    frame.f_a4 = 0;
  }
  frame.f_a8 = 3;
  offset = GT_LOAD_FN(GenVfn_000c62bc_1, GT_LOAD_P(GenVt_000c62bc_obj1, ((GenObj_rem_000c62bc_obj1 *) GT_LOAD_P(void, value3->f_c_ptr))->f_0)->f_18)(GT_LOAD_P(void, value3->f_c_ptr));
  if (offset == 0)
  {
    frame.f_a0 = 6;
  }
  else
  {
    frame.f_a0 = GT_LOAD_FN(GenVfn_000c62bc_2, GT_LOAD_P(GenVt_000c62bc_obj1, ((GenObj_rem_000c62bc_obj1 *) GT_LOAD_P(void, value3->f_c_ptr))->f_0)->f_24)(GT_LOAD_P(void, value3->f_c_ptr), value4);
  }
  frame.f_9c = 0;
  frame.f_94 = 0;
  offset = 0;
  frame.f_98 = value2;
  entry = (void *) GT_LOAD_FN(GenVfn_000c62bc_3, GT_LOAD_P(GenVt_000c62bc_obj1, ((GenObj_rem_000c62bc_obj1 *) GT_LOAD_P(void, value3->f_c_ptr))->f_0)->f_1c)(GT_LOAD_P(void, value3->f_c_ptr));
  GT_LOAD_FN(GenVfn_000c62bc_4, GT_LOAD_P(GenVt_000c62bc_ptr, entry->f_0)->f_8)(entry, value3->f_c, &frame.f_a8);
  frame.f_50 = frame.f_90;
  frame.f_4c = frame.f_8c;
  gen_callee_8dba8d_001505bc(frame.f_e0);
  frame.f_b4 = '\x01';
  object7->f_0 = frame.f_80;
  object7->f_8 = gt_fpu_bits(GenNegF(frame.f_7c));
  frame.f_dc = value;
  frame.f_d8 = GenNegF(frame.f_7c);
  label_1:
  frame.f_b0 = value5;

  frame.f_ac = value6;
  label_2:
  do
  {
    entry = GT_LOAD_P(GenObj_rem_000c62bc_ptr, value3->f_14);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_000c62bc_5, GT_LOAD_P(GenVt_000c62bc_ptr, entry->f_0)->f_18)(entry, frame.f_e0);
    }
    word = 1 < offset;
    if (frame.f_b4 == '\0')
    {
      object7->f_4 = frame.f_d4;
      value5 = frame.f_b0;
      value6 = frame.f_ac;
      if (object8 != 0)
      {
        frame.f_a4 = frame.f_c4;
        frame.f_a8 = frame.f_c8;
        frame.f_a0 = frame.f_c0;
        frame.f_9c = 0;
        fvalue = (float) gen_callee_a7fe58_00346744(&frame.f_a8);
        gen_callee_35b771_003466a0(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_a8);
        object8->f_4 = frame.f_a4;
        object8->f_0 = frame.f_a8;
        object8->f_8 = frame.f_a0;
      }
      label_3:
      return (((u64) value6) << 32) | ((u32) value5);

    }
    offset = offset + 1;
    if (word)
    {
      object7->f_4 = frame.f_78;
      if (object8 != 0)
      {
        object8->f_4 = 0x3f800000;
        object8->f_8 = 0;
        object8->f_0 = 0;
      }
      goto label_3;
    }
    if (2 < offset)
      goto label_3;
    if (offset != 1)
    {
      if (offset == 2)
      {
        frame.f_b0 = frame.f_50;
        frame.f_ac = frame.f_4c;
        goto label_2;
      }
      goto label_1;
    }
    frame.f_b0 = frame.f_88;
    frame.f_ac = frame.f_84;
  }
  while (1);

}
