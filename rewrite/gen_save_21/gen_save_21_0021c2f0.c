/* GT PSP EBOOT 0x0021c2f0 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021c2f0(u8 *object, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0021c2f0 frame;
  s32 state;
  u32 result;
  (void) value2;
  (void) value3;
  state = gen_callee_135f5f_002bf2a4();
  result = 0;
  if (state != 0)
  {
    result = gen_callee_4f53b1_002bf360(state, value4);
  }
  gen_callee_7fbf53_00293a6c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
