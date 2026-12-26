/* GT PSP EBOOT 0x002881ec - leaf helper */
#include "r5_up36.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up36_002881ec(void *source, GenObj_up36_arg1_682b06 *source_object)
{
  GenFrame_002881ec frame;
  u32 outcome;
  s32 status;
  void *data_ptr;
  data_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
  status = 0;
  if (data_ptr != 0)
  {
    outcome = callee_d2c2e4_00287f90(source, 0);
    status = callee_a6424d_00272f20(data_ptr, outcome);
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
