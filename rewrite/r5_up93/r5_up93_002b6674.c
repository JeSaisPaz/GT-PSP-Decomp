/* GT PSP EBOOT 0x002b6674 - leaf helper */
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

u32 r5_up93_002b6674(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenObj_up93_002b6674_tmp *entry;
  u32 word;
  (void) value;
  (void) value2;
  entry = gen_callee_b2f9e9_002b6410(value3, value4);
  word = 0;
  if (entry != 0)
  {
    word = entry->f_14;
  }
  return word;
}
