/* GT PSP EBOOT 0x002acd10 - leaf helper */
#include "r5_up62.h"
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

u32 r5_up62_002acd10(GenObj_up62_arg0_9a9f66 *source, u8 *source_object)
{
  GenFrame_002acd10 frame;
  u16 byte_position;
  byte_position = source->f_14;
  source->f_14 = byte_position + (-1);
  callee_00281b1c(frame.f_20, byte_position);
  if (((void *) source_object) != frame.f_20)
  {
    callee_421647_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_3403e7_002579ec(frame.f_20);
}
