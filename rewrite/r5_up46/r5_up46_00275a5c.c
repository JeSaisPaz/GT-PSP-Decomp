/* GT PSP EBOOT 0x00275a5c - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up46_00275a5c(u8 *source_object, s32 *target_object, s32 *owner_object)
{
  GenFrame_00275a5c frame;
  callee_00293a6c(frame.f_20, (*target_object) != (*owner_object));
  if (((void *) source_object) != frame.f_20)
  {
    callee_421647_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_002579ec(frame.f_20);
}
