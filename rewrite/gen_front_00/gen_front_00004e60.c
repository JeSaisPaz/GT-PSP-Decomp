/* GT PSP EBOOT 0x00004e60 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00004e60(u32 *object, s32 value2, GenObj_front_arg2_81837a *object3)
{
  GenFrame_00004e60 frame;
  s32 state;
  GenObj_front_00004e60_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_front_00004e60_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00493fcc);
    }
    GT_LOAD_FN(GenVfn_00004e60_1, GT_LOAD_P(GenVt_00004e60_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    gen_callee_00004690(frame.f_28, &frame.f_2c);
    if (object != frame.f_28)
    {
      gen_callee3_00257ad8(object, frame.f_28[0]);
    }
    gen_callee2_002579ec(frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
  }
  return;
}
