/* GT PSP EBOOT 0x002bd474 - leaf helper */
#include "r5_up101.h"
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

u32 r5_up101_002bd474(GenObj_up101_arg0_793d3d *source)
{
  u32 flags;
  s32 byte_position;
  s32 slot;
  u32 stride;
  if (source->f_3c == 0)
  {
    label_1:
    flags = 1;

  }
  else
  {
    stride = 0;
    slot = 0;
    byte_position = source->f_38;
    while (1)
    {
      stride = stride + 1;
      byte_position = byte_position + slot;
      slot = slot + 0x2c;
      byte_position = callee_002be230(byte_position);
      if (byte_position != 0)
        break;
      if (source->f_3c <= stride)
        goto label_1;
      byte_position = source->f_38;
    }

    flags = 0;
  }
  return flags;
}
