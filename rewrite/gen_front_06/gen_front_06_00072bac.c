/* GT PSP EBOOT 0x00072bac - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00072bac(u32 *object, u32 value2)
{
  GenFrame_00072bac frame;
  void *handle;
  s8 *handle2;
  s8 *handle3;
  s32 state;
  u32 result;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  result = gen_callee_5eb279_00373bfc(handle);
  handle2 = gen_callee_638d9f_002b456c(frame.f_3c);
  handle3 = gen_callee_638d9f_002b456c(frame.f_3c);
  if ((handle2 != 0) && ((*handle2) == '\0'))
  {
    handle2 = 0;
  }
  if ((handle3 != 0) && ((*handle3) == '\0'))
  {
    handle3 = 0;
  }
  gen_callee_0bd0b8_000671ac(*object, result, handle2, handle3);
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
