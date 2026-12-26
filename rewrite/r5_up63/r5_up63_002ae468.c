/* GT PSP EBOOT 0x002ae468 - leaf helper */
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

u32 r5_up63_002ae468(GenObj_up63_arg0_13f2c0 *source, u8 *source_object)
{
  GenFrame_002ae468 frame;
  u8 byte_position;
  byte_position = source->f_14;
  source->f_14 = byte_position + '\x01';
  callee_00281b1c(frame.f_20, byte_position);
  if (((void *) source_object) != frame.f_20)
  {
    callee_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_002579ec(frame.f_20);
}
