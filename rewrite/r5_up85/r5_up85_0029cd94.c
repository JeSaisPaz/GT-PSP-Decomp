/* GT PSP EBOOT 0x0029cd94 - leaf helper */
#include "r5_up85.h"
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

void r5_up85_0029cd94(u32 *source_object, u32 source, u32 *target_object)
{
  (void) source;
  if (source_object == target_object)
  {
    return;
  }
  callee_421647_00257ad8(source_object, *target_object);
  return;
}
