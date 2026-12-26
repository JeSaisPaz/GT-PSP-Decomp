/* GT PSP EBOOT 0x00286034 - leaf helper */
#include "gen_bulk2_26_d.h"

void fn_str_hexception_00286034(u32 value, u32 value2, s32 value3, GenObj_26_d_arg3_7a5ecf *object4)
{
  GenFrame_00286034 frame;
  s32 state;
  u32 *handle;
  GenObj_26_d_00286034_ptr2 *entry;
  (void) value;
  GT_STORE_P(frame.f_28 , gen_arru8_00570fdc);
  if (value3 == 1)
  {
    entry = GT_LOAD_P(GenObj_26_d_00286034_ptr2, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004adad4);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00286034_ptr2, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00286034_1, GT_LOAD_P(GenVt_00286034_ptr2, entry->f_0)->f_c)(&frame.f_2c, entry);
    gen_callee_003815e0(&frame.f_28, &frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_2f);
    }
  }
  gen_callee_00285aa0(&frame.f_24, value2);
  if (frame.f_24 == 0)
  {
    gen_callee_00257b7c(gen_str_004adb60);
  }
  gen_callee_00285f54(frame.f_24, &frame.f_28);
  gen_callee2_002579ec(&frame.f_24);
  handle = GT_LOAD_P(void, frame.f_28) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee2_0035c804(GT_LOAD_P(void, frame.f_28) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, &frame.f_30);
  }
  return;
}
