/* GT PSP EBOOT 0x00292aa0 - leaf helper */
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

u32 r5_up78_00292aa0(GenObj_up78_arg0_13f2c0 *source, u8 *source_object)
{
  GenFrame_00292aa0 frame;
  s8 flags;
  flags = source->f_14 + '\x01';
  source->f_14 = flags;
  callee_00281b1c(frame.f_20, (s32) flags);
  if (((void *) source_object) != frame.f_20)
  {
    callee_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_002579ec(frame.f_20);
}
