/* GT PSP EBOOT 0x002309bc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002309bc(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_b6760a *object4)
{
  GenFrame_002309bc frame;
  u32 result;
  s32 word;
  GenObj_save_23_002309bc_ptr *entry;
  (void) value2;
  if (value3 == 0)
  {
    gen_callee_68ee1a_002303c4(&frame.f_1c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_002309bc_1, frame.f_1c) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(GenObj_save_23_GenObjNest_002309bc_1, frame.f_1c)->f_20;
    }
    gen_callee_be5e01_00281b1c(frame.f_18, result);
    if (object != frame.f_18)
    {
      gen_callee_421647_00257ad8(object, frame.f_18[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_18);
    gen_callee_3403e7_002579ec(&frame.f_1c);
  }
  else
    if (value3 == 1)
  {
    gen_callee_68ee1a_002303c4(&frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
      entry = GT_LOAD_P(GenObj_save_23_002309bc_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_002309bc_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e20);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_002309bc_1, GT_LOAD_P(GenVt_002309bc_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_dab284_002300d4(frame.f_20, result);
    gen_callee_5725f3_002579ec(&frame.f_20);
  }
  return;
}
