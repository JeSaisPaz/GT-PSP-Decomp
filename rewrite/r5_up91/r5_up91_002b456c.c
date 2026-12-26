/* GT PSP EBOOT 0x002b456c - leaf helper */
#include "r5_up91.h"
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

u8 *r5_up91_002b456c(u32 value)
{
  u8 *handle;
  handle = gen_callee_d60af5_002b4430(value, 0);
  if (handle == 0)
  {
    handle = gen_arru8_0048c518;
  }
  return handle;
}
