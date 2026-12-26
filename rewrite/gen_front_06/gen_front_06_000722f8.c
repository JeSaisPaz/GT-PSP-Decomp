/* GT PSP EBOOT 0x000722f8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000722f8(u32 value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenFrame_000722f8 frame;
  s8 *handle;
  void *handle2;
  s32 state;
  (void) value2;
  gen_callee_8f6f21_002b45f0(frame.f_3c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_3c);
  handle2 = gen_callee_5d79c2_00071878(value, 0);
  if (((handle2 != 0) && (handle != 0)) && ((*handle) != '\0'))
  {
    do
    {
      gen_callee_b0620e_001070f4(handle2, handle, value3);
      handle = gen_callee_638d9f_002b456c(frame.f_3c);
      if (handle == 0)
        break;
    }
    while ((*handle) != '\0');
  }
  if (((GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_3c[0]) + (-0xc), frame.f_40);
  }
  return;
}
