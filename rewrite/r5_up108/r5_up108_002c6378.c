/* GT PSP EBOOT 0x002c6378 - leaf helper */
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

u32 r5_up108_002c6378(GenObj_up108_arg0_908fb8 *source, u32 input, GT_PTR32(void) *source_object)
{
  u32 flags;
  flags = 0x80001000;
  if ((input < source->f_220) && (source_object != 0))
  {
    GT_STORE_P(*source_object, ((u8 *) source) + (input * 0x44));
    flags = 0;
  }
  return flags;
}
