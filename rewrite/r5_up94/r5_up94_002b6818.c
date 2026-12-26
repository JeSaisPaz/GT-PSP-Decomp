/* GT PSP EBOOT 0x002b6818 - leaf helper */
#include "r5_up94.h"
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

u32 r5_up94_002b6818(u32 source, u32 input, u32 target, u32 payload)
{
  GenObj_up94_002b6818_tmp *node;
  u32 flags;
  (void) source;
  (void) input;
  node = callee_002b6410(target, payload);
  flags = 0;
  if (node != 0)
  {
    flags = node->f_1c;
  }
  return flags;
}
