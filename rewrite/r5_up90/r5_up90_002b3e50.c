/* GT PSP EBOOT 0x002b3e50 - leaf helper */
#include "r5_up90.h"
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

u32 r5_up90_002b3e50(GenObj_up90_arg0_888fa2 *source, void *input)
{
  s32 status;
  u32 byte_position;
  u32 lock_status;
  lock_status = source->f_1480;
  if (0 < ((s32) lock_status))
  {
    byte_position = 0;
    do
    {
      status = callee_430de6_00331fd8(source, input);
      source = ((void *) source) + 0xa4;
      if (status == 0)
        goto label_1;
      byte_position = byte_position + 1;
    }
    while (lock_status != byte_position);
  }
  byte_position = 0xffffffff;
  label_1:
  return (~byte_position) >> 0x1f;

}
