/* GT PSP EBOOT 0x002719bc - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

s32 r5_up44_002719bc(GenObj_up44_arg0_3aed50 *source_object)
{
  s32 flags;
  s32 byte_position;
  byte_position = (source_object->f_4 - source_object->f_0) >> 2;
  flags = 1;
  if (1 < byte_position)
  {
    flags = byte_position + (-1);
  }
  return flags;
}
