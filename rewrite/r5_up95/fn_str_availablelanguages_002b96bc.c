/* GT PSP EBOOT 0x002b96bc - leaf helper */
#include "r5_up95.h"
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

void fn_str_availablelanguages_002b96bc(s32 source, s32 input)
{
  if (source == 1)
  {
    if (input == 0xffff)
    {
      callee_0041621c(gen_arru32_004fbac4, gen_str_004b03bc);
      return;
    }
  }
  else
    if ((source == 0) && (input == 0xffff))
  {
    callee_004162d4(gen_arru32_004fbac4);
    return;
  }
  return;
}
