/* GT PSP EBOOT 0x0026dd64 - leaf helper */
#include "r5_up40.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up40_0026dd64(void *source, GenObj_up40_arg1_682b06 *source_object)
{
  GenFrame_0026dd64 frame;
  u32 outcome;
  s32 status;
  void *data_ptr;
  data_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
  status = 0;
  if (data_ptr != 0)
  {
    outcome = callee_0026d9b8(source, 0);
    status = callee_00272f20(data_ptr, outcome);
    if (status == 0)
    {
      callee_00272aa0(frame.f_30);
      if (frame.f_30[0] != 0)
      {
        callee_443aaf_00257ad8(source, frame.f_30[0]);
      }
      callee_5725f3_002579ec(frame.f_30);
      return (u8) (frame.f_30[0] != 0);
    }
    status = source_object->f_0;
  }
  callee_443aaf_00257ad8(source, status);
  return (u8) (1);
}
