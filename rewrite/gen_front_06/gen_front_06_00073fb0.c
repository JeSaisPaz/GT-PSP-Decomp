/* GT PSP EBOOT 0x00073fb0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00073fb0(u32 *object, u32 value2)
{
  GenFrame_00073fb0 frame;
  void *handle;
  s32 state;
  s32 offset;
  float fvalue;
  s32 state2;
  gen_callee_8f6f21_002b45f0(frame.f_40, value2);
  gen_callee_717f63_000715e4(object, &frame.f_30, frame.f_40, 3);
  frame.f_24 = 0;
  handle = gen_callee_638d9f_002b456c(frame.f_40);
  state = gen_callee_5eb279_00373bfc(handle);
  if (2 < frame.f_38)
  {
    frame.f_4c = frame.f_30;
    frame.f_48 = frame.f_2c;
    frame.f_44 = frame.f_28;
    fvalue = (float) gen_callee_5996a8_00346720(&frame.f_4c);
    gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_4c);
    frame.f_30 = frame.f_4c;
    frame.f_2c = frame.f_48;
    frame.f_28 = frame.f_44;
    offset = gen_callee_b93134_00066fa8(*object);
    if (state == 0)
    {
      gen_callee_3c414e_00078a78(offset + 4, &frame.f_30);
    }
    else
    {
      gen_callee_d1ccab_00078930(offset + 4, &frame.f_30);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_40[0]) + (-0xc)) != gen_arru8_00571298) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_40[0]) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_40[0]) + (-0xc), frame.f_50);
  }
  return;
}
