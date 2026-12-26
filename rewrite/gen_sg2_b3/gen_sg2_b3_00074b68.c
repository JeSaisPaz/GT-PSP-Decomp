/* GT PSP EBOOT 0x00074b68 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b3_00074b68(u32 *object, u32 value2)
{
  GenFrame_00074b68 frame;
  u32 result;
  s32 state;
  s32 state2;
  s32 offset;
  float fvalue;
  u64 result2;
  s32 state3;
  u8 *handle;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  result2 = gen_callee_58fe79_00373bf4(handle);
  fvalue = (float) gen_callee_67da7e_0036dec8((s32) result2, (s32) (((u64) result2) >> 0x20));
  if ((frame.f_34 < 1) || (fvalue < 0.0f))
  {
    fvalue = 0.0f;
  }
  state = gen_callee_8658e3_000672e0(*object);
  if (0 < state)
  {
    result = *object;
    offset = 0;
    while (1)
    {
      state2 = gen_callee_f0e4c4_00067c5c(result, offset);
      if ((state2 != 0) && ((state2 = gen_callee_35e578_000669a0(state2, 5), state2 != 0)))
      {
        gen_callee_320068_0006b89c(fvalue, state2);
      }
      if (state == (offset + 1))
        break;
      result = *object;
      offset = offset + 1;
    }

  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
