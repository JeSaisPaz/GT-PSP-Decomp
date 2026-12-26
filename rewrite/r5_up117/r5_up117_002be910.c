/* GT PSP EBOOT 0x002be910 - leaf helper */
#include "r5_up117.h"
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

u32 r5_up117_002be910(void *source, u8 *source_object, u8 input)
{
  u8 outcome;
  s32 status;
  *source_object = input;
  status = callee_7c29e5_002be87c(source);
  if (status == 0)
  {
    outcome = callee_002be894(source);
    *source_object = outcome;
  }
  return (u8) (status == 0);
}
