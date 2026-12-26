/* GT PSP EBOOT 0x00290a28 - leaf helper */
#include "r5_up76.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up76_00290a28(GenObj_up76_arg0_003363 *source, void *input, s32 target)
{
  s32 byte_position;
  u32 status;
  u32 lock_status;
  byte_position = source->f_1c;
  status = source->f_18;
  lock_status = byte_position + target;
  if (status < lock_status)
  {
    if (status == 0)
    {
      status = 1;
    }
    if (status < lock_status)
    {
      do
      {
        status = status << 1;
      }
      while (status < lock_status);
    }
    callee_002907f0(source, status);
    byte_position = source->f_1c;
  }
  callee_4306e1_00375a88((void *) (((u8 *) GT_LOAD_P(void, source->f_14)) + byte_position), input, target);
  source->f_1c = target + source->f_1c;
  return;
}
