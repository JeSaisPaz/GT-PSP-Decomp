/* GT PSP EBOOT 0x00074c78 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00074c78(u32 *object, u32 value2)
{
  GenFrame_00074c78 frame;
  void *handle;
  s32 state;
  float fvalue;
  u64 result;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  result = gen_callee_58fe79_00373bf4(handle);
  fvalue = (float) gen_callee_67da7e_0036dec8((s32) result, (s32) (((u64) result) >> 0x20));
  if (0 < frame.f_24)
  {
    if (0.0f <= fvalue)
    {
      if (10.0f < fvalue)
      {
        fvalue = 10.0f;
      }
    }
    else
    {
      fvalue = 0.0f;
    }
    gen_callee_becb0f_000670ec(fvalue, *object);
  }
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
