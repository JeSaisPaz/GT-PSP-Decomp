/* GT PSP EBOOT 0x002aeb50 - leaf helper */
#include "r5_up63.h"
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

s32 r5_up63_002aeb50(GenObj_up63_arg0_a093de *source)
{
  s32 status;
  s32 lock_status;
  status = callee_0026d07c(source);
  if (status == 0xd)
  {
    lock_status = callee_0026d07c(source);
    status = 10;
    if (lock_status != 10)
    {
      callee_0026cd40(source, lock_status);
      status = 10;
    }
  }
  else
    if (status != 10)
  {
    return status;
  }
  source->f_24 = source->f_24 + 1;
  return status;
}
