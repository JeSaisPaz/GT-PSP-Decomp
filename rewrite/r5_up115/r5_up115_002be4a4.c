/* GT PSP EBOOT 0x002be4a4 - leaf helper */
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

void r5_up115_002be4a4(GenObj_up115_arg0_293613 *source, s32 input)
{
  s32 byte_position;
  s32 slot;
  slot = source->f_24;
  byte_position = callee_002be6bc(GT_LOAD_P(s32, source->f_14));
  source->f_28 = (input * 0x10000) + (-1);
  source->f_24 = (slot + ((byte_position + 1) * (-0x10000))) + (input * 0x10000);
  source->f_10 = 0;
  return;
}
