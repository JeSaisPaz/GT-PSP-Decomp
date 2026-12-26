/* GT PSP EBOOT 0x0026f0d8 - leaf helper */
#include "r5_up41.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up41_0026f0d8(void *value, GenObj_up41_arg1_682b06 *object2)
{
  GenFrame_0026f0d8 frame;
  u32 result;
  s32 state;
  void *handle;
  handle = (void *) GT_LOAD_P(void, object2->f_0_ptr);
  state = 0;
  if (handle != 0)
  {
    result = gen_callee_e82079_0026ecc0(value, 0);
    state = gen_callee_a6424d_00272f20(handle, result);
    if (state == 0)
    {
      gen_callee_db2f55_0029e57c(frame.f_30, object2);
      if (frame.f_30[0] != 0)
      {
        gen_callee_443aaf_00257ad8(value, frame.f_30[0]);
      }
      gen_callee_5725f3_002579ec(frame.f_30);
      return (u8) (frame.f_30[0] != 0);
    }
    state = object2->f_0;
  }
  gen_callee_443aaf_00257ad8(value, state);
  return (u8) (1);
}
