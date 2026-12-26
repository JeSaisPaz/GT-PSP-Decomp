/* GT PSP EBOOT 0x002672bc - leaf helper */
#include "gen_bulk2_26_misc.h"

void fn_str_hstringstream_002672bc(u32 value, u32 value2, s32 value3, GenObj_26_misc_arg3_39f4d4 *object4)
{
  GenFrame_002672bc frame;
  s32 state;
  u32 result;
  u32 result2;
  GenObj_26_misc_002672bc_ptr *entry;
  (void) value;
  if (value3 == 1)
  {
    entry = GT_LOAD_P(GenObj_26_misc_002672bc_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac504);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002672bc_ptr, entry->f_0);
    }
    state = GT_LOAD_FN(GenVfn_002672bc_1, GT_LOAD_P(GenVt_002672bc_ptr, entry->f_0)->f_d4)(entry);
    if (state != 0)
    {
      entry = GT_LOAD_P(GenObj_26_misc_002672bc_ptr, object4->f_0);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004ac504);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002672bc_ptr, entry->f_0);
      }
      result = GT_LOAD_FN(GenVfn_002672bc_2, GT_LOAD_P(GenVt_002672bc_ptr, entry->f_0)->f_dc)(entry, 0);
      entry = GT_LOAD_P(GenObj_26_misc_002672bc_ptr, object4->f_0);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004ac504);
      }
      result2 = GT_LOAD_FN(GenVfn_002672bc_3, GT_LOAD_P(GenVt_002672bc_ptr, entry->f_0)->f_d8)(entry);
      gen_callee_003fcad4(frame.f_28, result, result2, frame.f_2f);
      gen_callee_00266f48(&frame.f_2c, value2);
      if (frame.f_2c == 0)
      {
        gen_callee_00257b7c(gen_str_004ac584);
      }
      gen_callee_00266d7c(frame.f_2c, frame.f_28);
      gen_callee_002579ec(&frame.f_2c);
      if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), &frame.f_30);
      }
    }
  }
  return;
}
