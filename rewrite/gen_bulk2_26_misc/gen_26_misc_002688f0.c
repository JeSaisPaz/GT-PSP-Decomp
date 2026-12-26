/* GT PSP EBOOT 0x002688f0 - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_002688f0(u32 *object, GenObj_26_misc_arg1_23652a *object2, s32 value3, GenObj_26_misc_arg1_23652a *object4)
{
  GenFrame_002688f0 frame;
  u32 result;
  s32 word;
  GenObj_26_misc_002688f0_ptr *entry;
  if (value3 == 0)
  {
    entry = GT_LOAD_P(GenObj_26_misc_002688f0_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac6b8);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_002688f0_1, GT_LOAD_P(GenVt_002688f0_ptr, entry->f_0)->f_38)(entry);
    gen_callee_0026f34c(frame.f_18, result);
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
      entry = GT_LOAD_P(GenObj_26_misc_002688f0_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_misc_002688f0_ptr, object4->f_0);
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
    result = GT_LOAD_FN(GenVfn_002688f0_1, GT_LOAD_P(GenVt_002688f0_ptr, entry->f_0)->f_3c)(entry);
    result = gen_callee_002681d8(frame.f_20, result);
    gen_callee_0026f34c(&frame.f_1c, result);
    if (object != (&frame.f_1c))
    {
      gen_callee_00257ad8(object, frame.f_1c);
    }
    gen_callee2_002579ec(&frame.f_1c);
    gen_callee_002579ec(&frame.f_20);
  }
  return;
}
