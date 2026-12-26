/* GT PSP EBOOT 0x002c37b0 - leaf helper */
#include "r5_up105.h"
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

void r5_up105_002c37b0(GenObj_up105_arg0_c9b1c0 *source)
{
  s32 status;
  callee_00330888(((void *) source) + 8);
  if (source->f_560 == 0.0f)
  {
    source->f_566 = 0;
  }
  status = source->f_56c;
  source->f_56c_u32 = 0;
  callee_fc257e_00330b24(((void *) source) + 8);
  if (status != 0)
  {
    callee_002c29c0(status);
  }
  source->f_5a4 = 0;
  return;
}
