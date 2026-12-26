/* GT PSP EBOOT 0x0021cec0 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mstreamplayer_0021cec0(u32 *object, u32 value2, s32 value3, GenObj_save_21_arg3_6b46d4 *object4)
{
  GenFrame_0021cec0 frame;
  s32 word;
  GenObj_save_21_0021cec0_ptr *entry;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_df69ad_0021ccc8(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_21_GenObjNest_0021cec0_1, frame.f_20) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a67f4);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(GenObj_save_21_GenObjNest_0021cec0_1, frame.f_20)->f_1c;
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
    gen_callee_df69ad_0021ccc8(frame.f_18, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_21_GenObjNest_0021cec0_1, frame.f_18[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a67f4);
      entry = GT_LOAD_P(GenObj_save_21_0021cec0_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_21_0021cec0_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a67ec);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0021cec0_1_f, GT_LOAD_P(GenVt_0021cec0_ptr, entry->f_0)->f_54)(entry));
    GT_LOAD_P(GenObj_save_21_GenObjNest_0021cec0_1, frame.f_18[0])->f_1c = result;
    return gen_callee_3403e7_002579ec(frame.f_18);
  }
}
