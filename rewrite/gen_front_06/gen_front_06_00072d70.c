/* GT PSP EBOOT 0x00072d70 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00072d70(u32 *object, u32 value2)
{
  GenFrame_00072d70 frame;
  void *handle;
  s32 state;
  s32 offset;
  s32 state2;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  state = gen_callee_5eb279_00373bfc(handle);
  offset = gen_callee_b93134_00066fa8(*object);
  gen_callee_d4746f_00078968(offset + 4, state != 0);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
