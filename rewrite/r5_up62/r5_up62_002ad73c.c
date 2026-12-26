/* GT PSP EBOOT 0x002ad73c - leaf helper */
#include "r5_up62.h"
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

u32 r5_up62_002ad73c(void *source, GenObj_up62_arg1_682b06 *source_object)
{
  GenFrame_002ad73c frame;
  u32 outcome;
  s32 status;
  void *data_ptr;
  data_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
  status = 0;
  if (data_ptr != 0)
  {
    outcome = callee_002ad304(source, 0);
    status = callee_00272f20(data_ptr, outcome);
    if (status == 0)
    {
      callee_0029e5f0(frame.f_30, source_object);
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
