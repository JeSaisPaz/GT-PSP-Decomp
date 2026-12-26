/* GT PSP EBOOT 0x0023313c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_0023313c(void *value, s32 value2, u32 *object3, s32 *object4)
{
  GenFrame_0023313c frame;
  s32 state;
  u8 *handle;
  state = gen_callee_85a863_003448bc(value2 + 0x14, *object3, *object4);
  handle = frame.f_1f;
  if (state == 0)
  {
    state = *object4;
    handle = &frame.f_20;
  }
  gen_callee_71c6bd_00381eb8(value, state, handle);
  return value;
}
