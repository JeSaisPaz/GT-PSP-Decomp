/* GT PSP EBOOT 0x002c35f8 - leaf helper */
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

void r5_up104_002c35f8(float fvalue, GenObj_up104_arg1_4c40f0 *source)
{
  float fvalue2;
  callee_00330888(((void *) source) + 8);
  fvalue2 = 64.0f;
  source->f_558 = 0;
  if (0.015625f < fvalue)
  {
    fvalue2 = GenDivF(1.0f, fvalue);
  }
  source->f_55c = fvalue2;
  source->f_560 = 0;
  callee_00330b24(((void *) source) + 8);
  return;
}
