/* GT PSP EBOOT 0x000747f4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000747f4(u32 *object, u32 value2)
{
  GenFrame_000747f4 frame;
  void *handle;
  void *handle2;
  s32 state;
  u32 result;
  u32 result2;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  result = gen_callee_5eb279_00373bfc(handle);
  handle2 = gen_callee_638d9f_002b456c(frame.f_2c);
  result2 = gen_callee_5eb279_00373bfc(handle2);
  if (0 < frame.f_24)
  {
    gen_callee_6e6665_00068b54(*object, result2, result);
  }
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
