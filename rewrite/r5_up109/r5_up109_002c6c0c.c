/* GT PSP EBOOT 0x002c6c0c - leaf helper */
#include "r5_up109.h"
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

s32 r5_up109_002c6c0c(s32 source)
{
  GenFrame_002c6c0c frame;
  s32 status;
  status = callee_002c630c(source, frame.f_50, 0x40);
  if ((-1) < status)
  {
    status = callee_002c6a20(source, frame.f_50, source, 8, source + 0x220);
  }
  return status;
}
