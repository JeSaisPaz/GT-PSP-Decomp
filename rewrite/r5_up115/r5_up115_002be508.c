/* GT PSP EBOOT 0x002be508 - leaf helper */
#include "r5_up115.h"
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

void r5_up115_002be508(GenObj_up115_arg0_67e302 *source, u32 input, s32 target)
{
  (void) input;
  if (target < 0)
  {
    callee_002be6bc(GT_LOAD_P(s32, source->f_14));
    return;
  }
  return;
}
