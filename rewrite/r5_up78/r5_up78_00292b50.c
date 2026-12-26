/* GT PSP EBOOT 0x00292b50 - leaf helper */
#include "r5_up78.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up78_00292b50(GenObj_up78_arg0_b39130 *source, u8 *source_object)
{
  GenFrame_00292b50 frame;
  s8 byte_position;
  byte_position = source->f_14;
  source->f_14 = byte_position + '\x01';
  callee_00281b1c(frame.f_20, (s32) byte_position);
  if (((void *) source_object) != frame.f_20)
  {
    callee_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_002579ec(frame.f_20);
}
