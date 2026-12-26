/* GT PSP EBOOT 0x00268a10 - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_00268a10(u32 *object, GenObj_26_misc_arg1_8afce4 *object2, s32 value3, GenObj_26_misc_arg1_8afce4 *object4)
{
  GenFrame_00268a10 frame;
  u32 result;
  s32 word;
  GenObj_26_misc_00268a10_ptr *entry;
  if (value3 == 0)
  {
    entry = GT_LOAD_P(GenObj_26_misc_00268a10_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac6b8);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_00268a10_1, GT_LOAD_P(GenVt_00268a10_ptr, entry->f_0)->f_48)(entry);
    gen_callee_002ac22c(frame.f_18, result);
    if (object != frame.f_18)
    {
      gen_callee_00257ad8(object, frame.f_18[0]);
    }
    gen_callee2_002579ec(frame.f_18);
  }
  else
    if (value3 == 1)
  {
    gen_callee_00268410(&frame.f_20, object2);
    if (frame.f_20 == 0)
    {
      gen_callee_00257b7c(gen_str_004ac754);
      entry = GT_LOAD_P(GenObj_26_misc_00268a10_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_misc_00268a10_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac6b8);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_00268a10_1, GT_LOAD_P(GenVt_00268a10_ptr, entry->f_0)->f_3c)(entry);
    result = gen_callee_00268200(gt_ptr_from_u32(frame.f_20), result);
    gen_callee_002ac22c(&frame.f_1c, result);
    if (object != (&frame.f_1c))
    {
      gen_callee_00257ad8(object, frame.f_1c);
    }
    gen_callee2_002579ec(&frame.f_1c);
    gen_callee_002579ec(&frame.f_20);
  }
  return;
}
