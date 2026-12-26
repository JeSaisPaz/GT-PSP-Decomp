/* GT PSP EBOOT 0x002c0e60 - leaf helper */
#include "r5_up103.h"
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

void r5_up103_002c0e60(float fvalue, GenObj_up103_arg1_f9fe53 *source)
{
  float fvalue2;
  callee_003304e0(((void *) source) + 8);
  fvalue2 = 64.0f;
  source->f_25a0 = 0;
  if (0.015625f < fvalue)
  {
    fvalue2 = GenDivF(1.0f, fvalue);
  }
  source->f_25a8 = fvalue2;
  source->f_25ac = 0;
  callee_bdf83c_0033057c(((void *) source) + 8);
  return;
}
