/* GT PSP EBOOT 0x002c54e8 - leaf helper */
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

void r5_up107_002c54e8(float source, u32 unused, GenObj_up107_arg2_f2360b *input)
{
  (void) unused;
  GT_LOAD_P(GenObj_up107_GenObjNest_002c54e8_1, input->f_4)->f_18 = gt_fpu_bits(source);
  return;
}
