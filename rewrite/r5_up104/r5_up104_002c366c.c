/* GT PSP EBOOT 0x002c366c - leaf helper */
#include "r5_up104.h"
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

u32 r5_up104_002c366c(GenObj_up104_arg0_8b85a9 *source, u8 input)
{
  callee_00330888(((void *) source) + 8);
  if (source->f_560 == 0.0f)
  {
    source->f_565 = input;
  }
  return callee_00330b24(((void *) source) + 8);
}
