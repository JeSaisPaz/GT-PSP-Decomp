/* GT PSP EBOOT 0x002d4960 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002d4960(void *value, u32 value2, u32 *object3, u32 value4)
{
  GenFrame_002d4960 frame;
  s32 state;
  u32 result;
  state = gen_callee_2b26f3_002d4800(value, value2, frame.f_20);
  if (state == 0)
  {
    *object3 = value4;
  }
  else
  {
    result = gen_callee_5eb279_00373bfc(frame.f_20);
    *object3 = result;
    if ((gen_data_004dbb3c & 4) != 0)
    {
      gen_callee_ed9b1d_002d4464(gen_str_0048c8b4, value2, result);
      return *object3;
    }
  }
  return *object3;
}
