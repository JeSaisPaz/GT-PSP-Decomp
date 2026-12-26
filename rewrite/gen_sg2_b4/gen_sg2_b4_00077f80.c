/* GT PSP EBOOT 0x00077f80 - leaf helper */
#include "gen_sg2_b4.h"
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

float gen_sg2_b4_00077f80(s32 value, s32 value2, s32 value3, s32 value4)
{
  s32 state;
  float fvalue;
  float fvalue2;
  value = value - value2;
  fvalue = 0.0f;
  fvalue2 = 0.0f; /* original mtc1 zero,f2 at 0x77f84 before the branch */
  state = value - value4;
  if (value < 1)
  {
    state = value + value4;
    if (0 < (value + value4))
    {
      value3 = value3 - value4;
      goto label_1;
    }
  }
  else
    if (state < 0)
  {
    value3 = value3 - value4;
    goto label_1;
  }
  fvalue2 = gt_fpu_cvt_s_w(state);
  value3 = value3 - value4;
  label_1:
  return GenDivF(fvalue2, gt_fpu_cvt_s_w(value3));

}
