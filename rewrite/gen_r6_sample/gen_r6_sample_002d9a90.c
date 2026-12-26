/* GT PSP EBOOT 0x002d9a90 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_002d9a90(u32 value, void *value2)
{
  GenFrame_002d9a90 frame;
  gen_callee_002d98d8(value, value2, frame.f_30);
  if ((frame.f_30[0] & 0x20) == 0)
  {
    frame.f_18 = 0;
  }
  return frame.f_18;
}
