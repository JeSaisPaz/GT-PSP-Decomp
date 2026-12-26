/* GT PSP EBOOT 0x002bf9b0 - leaf helper */
#include "r5_up118.h"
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

u32 r5_r5_2b_2c_tail_002bf9b0(void *source, s32 input, u8 *source_object, s32 target)
{
  GenFrame_002bf9b0 frame;
  s32 status;
  u32 flags;
  void *data_ptr;
  data_ptr = (void *) (((u8 *) source) + 0x18c);
  *source_object = 0;
  status = callee_002bf8ac(source);
  flags = 0;
  if ((-1) < status)
  {
    if (0 < status)
    {
      input = GenSrem(input, status);
    }
    callee_003304e0(data_ptr);
    frame.f_28 = 0;
    status = callee_002bf5f0(source, frame.f_180, input);
    if (((status == 0) || ((frame.f_180[0] & 0x2000) == 0)) || ((status = callee_b6f245_00331f60(frame.f_128), target <= status)))
    {
      callee_0033057c(data_ptr);
      flags = 0;
    }
    else
    {
      callee_874113_00377b6c(source_object, frame.f_128);
      callee_0033057c(data_ptr);
      flags = 1;
    }
  }
  return flags;
}
