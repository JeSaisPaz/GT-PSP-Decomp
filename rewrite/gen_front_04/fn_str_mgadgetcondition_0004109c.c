/* GT PSP EBOOT 0x0004109c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mgadgetcondition_0004109c(u32 *object, u32 value2, s32 value3, GenObj_front_04_arg3_ea703f *object4)
{
  GenFrame_0004109c frame;
  void *handle;
  u32 result;
  s32 state;
  GenObj_front_04_0004109c_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_95e424_000407e8(&frame.f_24, gt_ptr_from_u32(value2));
    if (frame.f_24 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498948);
    }
    handle = gen_callee_45fb71_00040634(frame.f_24);
    gen_callee_5725f3_002579ec(&frame.f_24);
    entry = GT_LOAD_P(GenObj_front_04_0004109c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0004109c_ptr, entry->f_0);
    }
    result = GT_LOAD_FN(GenVfn_0004109c_1, GT_LOAD_P(GenVt_0004109c_ptr, entry->f_0)->f_3c)(entry);
    handle = gen_callee_459d1a_0008fb80(handle, result);
    gen_callee_fedb89_00381eb8(&frame.f_2c, handle, frame.f_2f);
    gen_callee_90caa8_002692d4(&frame.f_28, &frame.f_2c);
    if (object != (&frame.f_28))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_28);
    }
    gen_callee_3403e7_002579ec(&frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
    }
  }
  return;
}
