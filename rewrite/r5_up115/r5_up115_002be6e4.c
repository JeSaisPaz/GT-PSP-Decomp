/* GT PSP EBOOT 0x002be6e4 - leaf helper */
#include "r5_up115.h"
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

u32 r5_up115_002be6e4(u32 source, u32 input, s32 target)
{
  s32 byte_position;
  u32 item = *((u32 *) gt_ptr_from_u32(input)) + 8;
  if (0 < target)
  {
    byte_position = 0;
    do
    {
      byte_position = byte_position + 1;
      item = item + *((u8 *) gt_ptr_from_u32(item + 2));
    }
    while (target != byte_position);
  }
  callee_d41484_002be6d4(source, item);
  return source;
}
