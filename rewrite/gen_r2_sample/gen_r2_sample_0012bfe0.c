/* GT PSP EBOOT 0x0012bfe0 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_0012bfe0(s32 value, s32 value2, u8 *object3, u32 value4)
{
  u32 result;
  void *handle;
  *object3 = 0;
  if ((value != (-1)) || ((result = 0, value2 != (-1))))
  {
    result = gen_callee_001323fc();
    handle = gen_callee_001325f8(result, ((u64) (u32) (value2) << 32) | (u32) (value));
    if (handle == 0)
    {
      result = 0;
    }
    else
    {
      gen_callee_00378830(object3, handle, value4);
      result = 1;
    }
  }
  return result;
}
