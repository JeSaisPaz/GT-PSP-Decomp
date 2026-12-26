/* GT PSP EBOOT 0x00266308 - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_00266308(u32 value, u32 value2, s32 value3, GenObj_26_misc_arg3_7fdd3a *object4)
{
  GenFrame_00266308 frame;
  s32 state;
  GenObj_26_misc_00266308_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00265abc(&frame.f_24, gt_ptr_from_u32(value2));
    if (frame.f_24 == 0)
    {
      gen_callee_00257b7c(gen_str_004ac4c4);
    }
    entry = GT_LOAD_P(GenObj_26_misc_00266308_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac44c);
    }
    GT_LOAD_FN(GenVfn_00266308_1, GT_LOAD_P(GenVt_00266308_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    gen_callee_00265654(frame.f_28, &frame.f_2c);
    gen_callee_0026623c(frame.f_24 + 0x14, frame.f_28);
    gen_callee_00265d68(frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
    gen_callee_002579ec(&frame.f_24);
  }
  return;
}
