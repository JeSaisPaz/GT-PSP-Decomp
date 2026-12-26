/* GT PSP EBOOT 0x002c6674 - leaf helper */
#include "r5_up108.h"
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

s32 r5_up108_002c6674(u32 source, void *input, s32 target, s32 payload)
{
  GenFrame_002c6674 frame;
  s32 status;
  (void) source;
  if ((input == 0) || ((status = callee_002c64bc(input), status == 0)))
  {
    status = -0x7ffff000;
  }
  else
  {
    status = -0x7ffff000;
    if ((target != 0) && (payload != 0))
    {
      frame.f_70 = 0;
      status = callee_002c630c((void *) (((u8 *) input) + 8), frame.f_6c, 0x40);
      if (((-1) < status) && ((status = callee_002c6438((void *) (((u8 *) input) + 0x22c), &frame.f_70), (-1) < status)))
      {
        callee_0033367c(gt_ptr_from_u32(target), payload, gen_str_004b09a4, frame.f_6c, frame.f_70);
        return status;
      }
    }
  }
  return status;
}
