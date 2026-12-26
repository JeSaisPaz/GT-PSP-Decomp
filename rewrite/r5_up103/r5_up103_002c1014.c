/* GT PSP EBOOT 0x002c1014 - leaf helper */
#include "r5_up103.h"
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

void r5_up103_002c1014(GenObj_up103_arg0_7481dc *source)
{
  s32 status;
  callee_003304e0(((void *) source) + 8);
  if (source->f_25ac == 0.0f)
  {
    source->f_25b2 = 0;
  }
  status = source->f_25b8;
  source->f_25b8_u32 = 0;
  callee_bdf83c_0033057c(((void *) source) + 8);
  if (status == 0)
  {
    return;
  }
  callee_0031799c(status);
  return;
}
