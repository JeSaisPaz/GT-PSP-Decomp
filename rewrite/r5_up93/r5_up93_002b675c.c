/* GT PSP EBOOT 0x002b675c - leaf helper */
#include "r5_up93.h"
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

u32 r5_up93_002b675c(u32 value, u32 value2, u32 value3)
{
  u32 *handle;
  u32 word;
  (void) value;
  (void) value2;
  handle = gen_callee_951149_002cfc14(value3);
  word = 0;
  if (handle != 0)
  {
    word = *handle;
  }
  return word;
}
