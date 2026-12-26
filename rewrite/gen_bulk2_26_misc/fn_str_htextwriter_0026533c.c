/* GT PSP EBOOT 0x0026533c - leaf helper */
#include "gen_bulk2_26_misc.h"

void fn_str_htextwriter_0026533c(u32 value, u32 value2, s32 value3, GenObj_26_misc_arg3_993b67 *object4)
{
  GenFrame_0026533c frame;
  s32 state;
  GenObj_26_misc_0026533c_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00264f54(frame.f_28, gt_ptr_from_u32(value2));
    if (frame.f_28[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ac41c);
    }
    entry = GT_LOAD_P(GenObj_26_misc_0026533c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ac3b8);
    }
    GT_LOAD_FN(GenVfn_0026533c_1, GT_LOAD_P(GenVt_0026533c_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    gen_callee_00264e00(frame.f_28[0], &frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
    gen_callee_002579ec(frame.f_28);
  }
  return;
}
