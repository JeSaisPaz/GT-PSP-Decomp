/* GT PSP EBOOT 0x002c8b50 - leaf helper */
#include "r5_up110.h"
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

void r5_up110_002c8b50(GenObj_up110_arg0_04c8cf *source, s32 input, u32 *source_object, u32 *target_object)
{
  GenObj_up110_002c8b50_tmp *node;
  if ((input < 0) || ((node = ((void *) source) + (input * 0xec), source->f_328 < input)))
  {
    *source_object = 0;
    *target_object = 0;
    return;
  }
  *source_object = node->f_3fc;
  *target_object = node->f_400;
  return;
}
