/* GT PSP EBOOT 0x00373654 - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00373654(u32 value)
{
  GenFrame_00373654 frame;
  void *handle;
  void *handle2;
  s32 state;
  s32 state2;
  handle = gen_callee_00375e68();
  handle2 = gen_callee_003756c4();
  if (handle != handle2)
  {
    gen_callee_00476960(gen_str_00492b9c, gen_str_00492b94);
    gen_callee_00476aa8(value);
  }
  gen_callee_00376e14(handle);
  state = gen_callee_003760a8(handle);
  state2 = gen_callee_004768e0();
  if (state2 != state)
  {
    gen_callee_004768d0(state, 0, 0, frame.f_20, 0);
    gen_callee_004768c8(state);
    gen_callee_00476aa8(value);
  }
  gen_callee_00476908(1, 0, 0, 0, 0);
  return;
}
