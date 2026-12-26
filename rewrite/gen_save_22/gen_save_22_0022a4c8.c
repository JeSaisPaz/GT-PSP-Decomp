/* GT PSP EBOOT 0x0022a4c8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022a4c8(void *value, GenObj_save_22_arg1_9eba0d *object2)
{
  GenFrame_0022a4c8 frame;
  u32 result;
  void *handle;
  void *handle2;
  handle2 = GT_LOAD_P(void, object2->f_0);
  handle = 0;
  if (handle2 != 0)
  {
    result = gen_callee_9ac619_00229dac(value, 0);
    handle = gen_callee_2796d8_00272f20(handle2, result);
    if (handle == 0)
    {
      gen_callee_d4a319_00272aa0(frame.f_30);
      if (frame.f_30[0] != 0)
      {
        gen_callee_443aaf_00257ad8(value, frame.f_30[0]);
      }
      gen_callee_5725f3_002579ec(frame.f_30);
      return (u8) (frame.f_30[0] != 0);
    }
    handle = GT_LOAD_P(void, object2->f_0);
  }
  gen_callee_05ffee_00257ad8(value, handle);
  return (u8) (1);
}
