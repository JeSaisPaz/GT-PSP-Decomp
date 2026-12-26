/* GT PSP EBOOT 0x002bedec - leaf helper */
#include "r5_up117.h"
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

s32 r5_up117_002bedec(GenObj_up117_arg0_9266ff *source)
{
  s32 status;
  s32 lock_status;
  lock_status = source->f_4;
  if (lock_status < 0)
  {
    status = callee_002bed6c(source);
    lock_status = -1;
    if (status != 0)
    {
      lock_status = source->f_4;
    }
  }
  return lock_status;
}
