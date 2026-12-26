/* GT PSP EBOOT 0x002202f8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_002202f8(u32 *object, s32 value2, u32 value3)
{
  GenFrame_002202f8 frame;
  u32 result;
  s32 state;
  if (0 < value2)
  {
    gen_callee_ec58b1_00268410(&frame.f_24, value3);
    result = gen_callee_7cb187_002b79e8(0);
    if (GT_LOAD_P(GenObj_save_22_002202f8_obj1, frame.f_24) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6cd8);
    }
    GT_LOAD_FN(GenVfn_002202f8_1, GT_LOAD_P(GenVt_002202f8_obj1, GT_LOAD_P(GenObj_save_22_002202f8_obj1, frame.f_24)->f_0)->f_c)(&frame.f_28, GT_LOAD_P(GenObj_save_22_002202f8_obj1, frame.f_24));
    result = gen_callee_be521a_002b7b20(result, GT_LOAD_P(u8, frame.f_28));
    if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), frame.f_30);
    }
    gen_callee_7fbf53_00293a6c(&frame.f_2c, result);
    if (object != (&frame.f_2c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_2c);
    }
    gen_callee_3403e7_002579ec(&frame.f_2c);
    gen_callee_3403e7_002579ec(&frame.f_24);
  }
  return;
}
