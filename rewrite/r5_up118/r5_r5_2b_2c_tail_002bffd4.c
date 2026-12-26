/* GT PSP EBOOT 0x002bffd4 - leaf helper */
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

u32 r5_r5_2b_2c_tail_002bffd4(s32 source, void *input)
{
  u32 status;
  s32 lock_status;
  status = callee_0fe562_00331f60(input);
  if (status < 0x80)
  {
    callee_002bf030(source + 0xc94);
    callee_53d216_00377b6c(source + 0xcac, input);
    lock_status = callee_002bfddc(gt_ptr_from_u32(source + 0x9dc),gt_ptr_from_u32(source + 0xcac));
    if (lock_status != 0)
    {
      return 1;
    }
  }
  return 0;
}
