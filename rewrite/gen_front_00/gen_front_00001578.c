/* GT PSP EBOOT 0x00001578 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00001578(void)
{
  GenFrame_00001578 frame;
  s32 state;
  u32 *handle;
  s32 state2;
  u32 *handle2;
  s32 offset;
  gen_callee_00299d14(frame.f_38);
  gen_callee_00257ad8(gen_arrs32_004de8a0, frame.f_38[0]);
  gen_callee2_002579ec(frame.f_38);
  state = gen_callee_00332278();
  handle = gen_callee_00332284();
  if (0 < state)
  {
    offset = 0;
    do
    {
      state2 = gen_data_004de8a0;
      offset = offset + 1;
      if (gen_data_004de8a0 == 0)
      {
        gen_callee_00257b7c(gen_str_00493c9c);
      }
      gen_callee_00381eb8(&frame.f_3c, *handle, frame.f_3f);
      gen_callee_00298650(state2, &frame.f_3c);
      handle = ((void *) handle) + 4;
      handle2 = (void *) (GT_LOAD_P(u8, frame.f_3c) + (-0xc));
      if ((handle2 != gen_arru32_00570fd0) && ((state2 = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state2 < 1)))
      {
        gen_callee_0038142c(handle2, &frame.f_40);
      }
    }
    while (state != offset);
  }
  gen_callee_00257cf4();
  return;
}
