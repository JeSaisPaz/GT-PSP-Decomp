/* GT PSP EBOOT 0x002354cc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mprogress_002354cc(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_3ce506 *object4)
{
  GenFrame_002354cc frame;
  s32 word;
  GenObj_save_23_002354cc_ptr *entry;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_007bef_002351f0(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_002354cc_1, frame.f_20) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9378);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(GenObj_save_23_GenObjNest_002354cc_1, frame.f_20)->f_1c;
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
    gen_callee_007bef_002351f0(frame.f_18, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_002354cc_1, frame.f_18[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9378);
      entry = GT_LOAD_P(GenObj_save_23_002354cc_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_002354cc_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a934c);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_002354cc_1, GT_LOAD_P(GenVt_002354cc_ptr, entry->f_0)->f_54)(entry));
    GT_LOAD_P(GenObj_save_23_GenObjNest_002354cc_1, frame.f_18[0])->f_1c = result;
    return gen_callee_3403e7_002579ec(frame.f_18);
  }
}
