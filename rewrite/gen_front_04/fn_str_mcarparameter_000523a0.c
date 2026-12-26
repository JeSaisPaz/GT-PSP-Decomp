/* GT PSP EBOOT 0x000523a0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_000523a0(u8 *object, u32 value2, s32 value3, GenObj_front_04_arg3_98a1e6 *object4)
{
  GenFrame_000523a0 frame;
  void *handle;
  s32 state;
  s32 state2;
  GenObj_front_04_000523a0_ptr *entry;
  (void) value2;
  gen_callee_cc26a2_000507c4(frame.f_2c, gt_ptr_from_u32(value2));
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_2c[0]);
  gen_callee_5725f3_002579ec(frame.f_2c);
  if (value3 < 1)
  {
    handle = gen_callee_5e0072_000a2164(handle);
    gen_callee_6e05c0_00281b1c(&frame.f_30, handle);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front_04_000523a0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(GenVfn_000523a0_1, GT_LOAD_P(GenVt_000523a0_ptr, entry->f_0)->f_3c)(entry);
    state2 = gen_callee_1652e6_000a2144(handle);
    if (((-1) < state) && (state < state2))
    {
      gen_callee_ec85b7_000a199c(handle, state);
    }
  }
  return;
}
