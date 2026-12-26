/* GT PSP EBOOT 0x00231aa4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00231aa4(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_0f9c34 *object4)
{
  GenFrame_00231aa4 frame;
  s32 word;
  GenObj_save_23_00231aa4_ptr *entry;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_6a1dc6_002314ec(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_00231aa4_1, frame.f_20) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8f04);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(GenObj_save_23_GenObjNest_00231aa4_1, frame.f_20)->f_24;
    }
    gen_callee_3d8a37_00283eec(&frame.f_1c, GenBitsF32(result));
    if (object != (&frame.f_1c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
    gen_callee_3403e7_002579ec(&frame.f_1c);
    return gen_callee_3403e7_002579ec(&frame.f_20);
  }
  else
  {
    gen_callee_6a1dc6_002314ec(frame.f_18, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_00231aa4_1, frame.f_18[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8f04);
      entry = GT_LOAD_P(GenObj_save_23_00231aa4_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_00231aa4_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00231aa4_1_f, GT_LOAD_P(GenVt_00231aa4_ptr, entry->f_0)->f_54)(entry));
    GT_LOAD_P(GenObj_save_23_GenObjNest_00231aa4_1, frame.f_18[0])->f_24 = result;
    return gen_callee_3403e7_002579ec(frame.f_18);
  }
}
