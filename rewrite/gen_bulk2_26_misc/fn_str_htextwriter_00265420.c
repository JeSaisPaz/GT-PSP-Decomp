/* GT PSP EBOOT 0x00265420 - leaf helper */
#include "gen_bulk2_26_misc.h"

void fn_str_htextwriter_00265420(u32 value, u32 value2, s32 value3, GenObj_26_misc_arg3_84647a *object4)
{
  GenFrame_00265420 frame;
  s8 word;
  s32 state;
  GenObj_26_misc_00265420_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00264f54(frame.f_28, gt_ptr_from_u32(value2));
    if (frame.f_28[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ac41c);
      entry = GT_LOAD_P(GenObj_26_misc_00265420_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_misc_00265420_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac3b8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00265420_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00265420_1, GT_LOAD_P(GenVt_00265420_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    if ((*((s32 *) (((GenObj_26_misc_GenObjNest_00265420_1 *) ((void *) GT_LOAD_P(GenObj_26_misc_GenObjNest_00265420_1, frame.f_2c) + (-4)))))) < 0)
    {
      word = GT_LOAD_P(GenObj_26_misc_GenObjNest_00265420_1, frame.f_2c)->f_0;
    }
    else
    {
      gen_callee_00384ff8(&frame.f_2c);
      word = GT_LOAD_P(GenObj_26_misc_GenObjNest_00265420_1, frame.f_2c)->f_0;
    }
    gen_callee2_00264d78(frame.f_28[0], (s32) word);
    if ((((void *) (((GenObj_26_misc_GenObjNest_00265420_1 *) ((void *) GT_LOAD_P(GenObj_26_misc_GenObjNest_00265420_1, frame.f_2c) + (-0xc))))) != ((void *) gen_arrs8_00570fd0)) && ((state = gen_callee_0035c804(((GenObj_26_misc_GenObjNest_00265420_1 *) ((void *) GT_LOAD_P(GenObj_26_misc_GenObjNest_00265420_1, frame.f_2c) + (-4))), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(((GenObj_26_misc_GenObjNest_00265420_1 *) ((void *) GT_LOAD_P(GenObj_26_misc_GenObjNest_00265420_1, frame.f_2c) + (-0xc))), frame.f_30);
    }
    gen_callee_002579ec(frame.f_28);
  }
  return;
}
