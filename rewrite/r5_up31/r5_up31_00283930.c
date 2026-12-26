/* GT PSP EBOOT 0x00283930 - leaf helper */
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

u32 r5_up31_00283930(GenObj_up31_arg0_8ca78a *value)
{
  float fvalue;
  u32 word;
  fvalue = value->f_14;
  word = (u32) gt_fpu_trunc_w(fvalue);
  if (2.1474836e+09f <= fvalue)
  {
    word = gt_fpu_trunc_w(GenSubF(fvalue, 2.1474836e+09f)) | 0x80000000;
  }
  return word;
}
