/* GT PSP EBOOT 0x002352c8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mprogress_002352c8(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_d1b2d3 *object4)
{
  GenFrame_002352c8 frame;
  s32 word;
  GenObj_save_23_002352c8_ptr *entry;
  u32 result;
  u32 result2;
  (void) value;
  if (value3 == 1)
  {
    entry = GT_LOAD_P(GenObj_save_23_002352c8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a934c);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result2 = 0;
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_002352c8_1, GT_LOAD_P(GenVt_002352c8_ptr, entry->f_0)->f_54)(entry));
  }
  else
  {
    result = 0x3f800000;
    result2 = 0;
    if (1 < value3)
    {
      entry = GT_LOAD_P(GenObj_save_23_002352c8_ptr, object4->f_0);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a934c);
        word = 0;
      }
      else
      {
        (void) word;
      }
      result2 = gt_fpu_bits(GT_LOAD_FN(GenVfn_002352c8_1, GT_LOAD_P(GenVt_002352c8_ptr, entry->f_0)->f_54)(entry));
      entry = GT_LOAD_P(GenObj_save_23_002352c8_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a934c);
      }
      result = gt_fpu_bits(GT_LOAD_FN(GenVfn_002352c8_1, GT_LOAD_P(GenVt_002352c8_ptr, entry->f_0)->f_54)(entry));
    }
  }
  gen_callee_842581_002351f0(frame.f_30, value2);
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9378);
  }
  gen_callee_88fa30_00234f98(gt_fpu_from_bits(result2), gt_fpu_from_bits(result), frame.f_30[0]);
  return gen_callee_5725f3_002579ec(frame.f_30);
}
