/* GT PSP EBOOT 0x000754dc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000754dc(u32 *object, u32 value2)
{
  GenFrame_000754dc frame;
  void *handle;
  s32 state;
  u32 result;
  s32 offset;
  u32 result2;
  s32 state2;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  result2 = gen_callee_5eb279_00373bfc(handle);
  if ((0 < frame.f_34) && ((state = gen_callee_8658e3_000672e0(*object), 0 < state)))
  {
    result = *object;
    offset = 0;
    while (1)
    {
      result = gen_callee_f0e4c4_00067c5c(result, offset);
      gen_callee_93789b_000718fc(object, result, result2);
      if (state == (offset + 1))
        break;
      result = *object;
      offset = offset + 1;
    }

  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
