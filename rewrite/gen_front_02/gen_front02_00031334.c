/* GT PSP EBOOT 0x00031334 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front02_00031334(void *value, GenObj_front02_arg1_9eba0d *object2)
{
  GenFrame_00031334 frame;
  u32 result;
  void *handle;
  void *handle2;
  handle2 = GT_LOAD_P(void, object2->f_0);
  handle = 0;
  if (handle2 != 0)
  {
    result = gen_callee_000310ac(value, 0);
    handle = gen_callee_00272f20(handle2, result);
    if (handle == 0)
    {
      gen_callee_00272aa0(frame.f_30);
      if (frame.f_30[0] != 0)
      {
        gen_callee2_00257ad8(value, frame.f_30[0]);
      }
      gen_callee2_002579ec(frame.f_30);
      return (u8) (frame.f_30[0] != 0);
    }
    handle = GT_LOAD_P(void, object2->f_0);
  }
  gen_callee_00257ad8(value, handle);
  return (u8) (1);
}
