/* GT PSP EBOOT 0x002838f8 - leaf helper */
#include "r5_up31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up31_002838f8(GenObj_up31_arg0_8ca78a *value)
{
  float fvalue;
  float fvalue2;
  fvalue = value->f_14;
  fvalue2 = GenSubF(fvalue, 2.1474836e+09f);
  if (fvalue < 2.1474836e+09f)
  {
    fvalue2 = fvalue;
  }
  return gt_fpu_trunc_w(fvalue2) & 0xffff;
}
