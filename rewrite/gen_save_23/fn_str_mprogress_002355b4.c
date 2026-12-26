/* GT PSP EBOOT 0x002355b4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mprogress_002355b4(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_841716 *object4)
{
  GenFrame_002355b4 frame;
  s32 word;
  GenObj_save_23_002355b4_ptr *entry;
  float fvalue;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_007bef_002351f0(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_002355b4_1, frame.f_20) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9378);
      fvalue = GenBitsF32((u32) 0);
    }
    else
    {
      fvalue = GenBitsF32((u32) GT_LOAD_P(GenObj_save_23_GenObjNest_002355b4_1, frame.f_20)->f_20);
    }
    gen_callee_3d8a37_00283eec(&frame.f_1c, fvalue);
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
    if (frame.f_18[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9378);
      entry = GT_LOAD_P(GenObj_save_23_002355b4_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_002355b4_ptr, object4->f_0);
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
    fvalue = GT_LOAD_FN(GenVfn_002355b4_1, GT_LOAD_P(GenVt_002355b4_ptr, entry->f_0)->f_54)(entry);
    gen_callee_0110ca_00234d28(fvalue, frame.f_18[0]);
    return gen_callee_5725f3_002579ec(frame.f_18);
  }
}
