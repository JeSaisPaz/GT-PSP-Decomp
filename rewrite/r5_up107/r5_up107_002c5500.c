/* GT PSP EBOOT 0x002c5500 - leaf helper */
#include "r5_up107.h"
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

void r5_up107_002c5500(float source, u32 unused, GenObj_up107_arg2_2111a3 *input, s32 target)
{
  (void) unused;
  if (target < 2)
  {
    *((u32 *) ((u8 *) GT_LOAD_P(void, input->f_4) + (target * 4) + 0x20)) = gt_fpu_bits(source);
  }
  return;
}
