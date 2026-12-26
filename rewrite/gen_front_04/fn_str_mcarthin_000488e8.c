/* GT PSP EBOOT 0x000488e8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarthin_000488e8(u32 *object, u32 value2, s32 value3, GenObj_front_04_arg3_6bcd97 *object4)
{
  GenFrame_000488e8 frame;
  s16 word;
  u16 result;
  s32 word2;
  GenObj_front_04_000488e8_ptr *entry;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_8e365f_00048868(&frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front_04_GenObjNest_000488e8_1, frame.f_20) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499094);
      word = 0;
    }
    else
    {
      word = GT_LOAD_P(GenObj_front_04_GenObjNest_000488e8_1, frame.f_20)->f_22;
    }
    gen_callee_be5e01_00281b1c(&frame.f_1c, (s32) word);
    if (object != (&frame.f_1c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
    gen_callee_3403e7_002579ec(&frame.f_1c);
    return gen_callee_3403e7_002579ec(&frame.f_20);
  }
  else
  {
    gen_callee_8e365f_00048868(frame.f_18, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front_04_GenObjNest_000488e8_2, frame.f_18[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499094);
      entry = GT_LOAD_P(GenObj_front_04_000488e8_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_front_04_000488e8_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049908c);
      word2 = 0;
    }
    else
    {
      (void) word2;
    }
    result = GT_LOAD_FN(GenVfn_000488e8_1, GT_LOAD_P(GenVt_000488e8_ptr, entry->f_0)->f_3c)(entry);
    GT_LOAD_P(GenObj_front_04_GenObjNest_000488e8_2, frame.f_18[0])->f_22 = result;
    return gen_callee_3403e7_002579ec(frame.f_18);
  }
}
