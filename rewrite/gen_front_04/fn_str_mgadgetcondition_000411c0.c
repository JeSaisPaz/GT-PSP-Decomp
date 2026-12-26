/* GT PSP EBOOT 0x000411c0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mgadgetcondition_000411c0(u32 *object, u32 value2, s32 value3, GenObj_front_04_arg3_5618f1 *object4)
{
  GenFrame_000411c0 frame;
  u32 result;
  s32 state;
  GenObj_front_04_000411c0_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_95e424_000407e8(&frame.f_28, gt_ptr_from_u32(value2));
    if (frame.f_28 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498948);
    }
    result = gen_callee_ffb5ec_00040634(frame.f_28);
    gen_callee_5725f3_002579ec(&frame.f_28);
    entry = GT_LOAD_P(GenObj_front_04_000411c0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_000411c0_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_000411c0_1, GT_LOAD_P(GenVt_000411c0_ptr, entry->f_0)->f_c)(&frame.f_24, entry);
    result = gen_callee_4b9074_0008fb0c(result, GT_LOAD_P(u8, frame.f_24));
    gen_callee_be5e01_00281b1c(&frame.f_2c, result);
    if (object != (&frame.f_2c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_2c);
    }
    gen_callee_3403e7_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_30);
    }
  }
  return;
}
