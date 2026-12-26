/* GT PSP EBOOT 0x002c6438 - leaf helper */
#include "r5_up108.h"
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

u32 r5_up108_002c6438(GenObj_up108_arg0_31e67e *source_object, void *source)
{
  u32 outcome;
  if (source_object->f_0 == 0)
  {
    return 0x80001002;
  }
  outcome = callee_002c6378(source_object->f_0, source_object->f_4, source);
  return outcome;
}
