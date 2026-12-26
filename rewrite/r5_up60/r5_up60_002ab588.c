/* GT PSP EBOOT 0x002ab588 - leaf helper */
#include "r5_up60.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up60_002ab588(void *value, GenObj_up60_arg1_682b06 *object2)
{
  GenFrame_002ab588 frame;
  u32 result;
  s32 state;
  void *handle;
  handle = (void *) GT_LOAD_P(void, object2->f_0_ptr);
  state = 0;
  if (handle != 0)
  {
    result = gen_callee_3bae31_002ab4bc(value, 0);
    state = gen_callee_a6424d_00272f20(handle, result);
    if (state == 0)
    {
      gen_callee_d4a319_00272aa0(frame.f_30);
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
