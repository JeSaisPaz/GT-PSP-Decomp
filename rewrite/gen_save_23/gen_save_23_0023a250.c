/* GT PSP EBOOT 0x0023a250 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023a250(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_4bbc27 *object4)
{
  GenFrame_0023a250 frame;
  s32 state;
  u32 result;
  GenObj_save_23_0023a250_ptr *entry;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_23_0023a250_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9898);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0023a250_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0023a250_1, GT_LOAD_P(GenVt_0023a250_ptr, entry->f_0)->f_c)(&frame.f_24, entry);
    gen_callee_d0f1d8_002398b0(&frame.f_2c, value2);
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_0023a250_1, frame.f_2c) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a98cc);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(GenObj_save_23_GenObjNest_0023a250_1, frame.f_2c)->f_14;
    }
    gen_callee_b48641_00239720(&frame.f_28, result, GT_LOAD_P(u8, frame.f_24));
    if (object != (&frame.f_28))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_28);
    }
    gen_callee_3403e7_002579ec(&frame.f_28);
    gen_callee_3403e7_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_30);
    }
  }
  return;
}
