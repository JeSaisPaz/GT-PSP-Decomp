/* GT PSP EBOOT 0x0027b140 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0027b140(u32 *object, u32 value2, s32 value3, GenObj_26_c_arg3_c3f60c *object4)
{
  GenFrame_0027b140 frame;
  s32 state;
  u32 result;
  GenObj_26_c_0027b140_ptr *entry;
  (void) value2;
  result = 0;
  if (value3 == 1)
  {
    gen_callee_002783a4(&frame.f_24, gt_ptr_from_u32(value2));
    if (frame.f_24 == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
      entry = GT_LOAD_P(GenObj_26_c_0027b140_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_c_0027b140_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad350);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0027b140_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0027b140_1, GT_LOAD_P(GenVt_0027b140_ptr, entry->f_0)->f_c)(&frame.f_28, entry);
    result = gen_callee_00278194(frame.f_24, &frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), frame.f_30);
    }
    gen_callee_002579ec(&frame.f_24);
  }
  gen_callee_00293a6c(&frame.f_2c, result);
  if (object != (&frame.f_2c))
  {
    gen_callee_00257ad8(object, frame.f_2c);
  }
  return gen_callee2_002579ec(&frame.f_2c);
}
