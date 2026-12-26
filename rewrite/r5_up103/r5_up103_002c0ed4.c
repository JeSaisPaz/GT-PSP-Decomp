/* GT PSP EBOOT 0x002c0ed4 - leaf helper */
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

void r5_up103_002c0ed4(float fvalue, GenObj_up103_arg1_b7ac44 *source)
{
  float fvalue2;
  callee_003304e0(((void *) source) + 8);
  if (0.0f < source->f_25a0)
  {
    fvalue2 = 64.0f;
    if (((u8) source->f_25b1) == '\0')
    {
      source->f_25a8 = 0;
      if (0.015625f < fvalue)
      {
        fvalue2 = GenDivF(1.0f, fvalue);
      }
      source->f_25ac = fvalue2;
      goto label_1;
    }
  }
  source->f_25b1_u8 = 0;
  source->f_25a0_u32 = GenBitsF32((u32) 0);
  source->f_25b2 = 0;
  source->f_25a8 = 0;
  source->f_25ac = GenBitsF32((u32) 0);
  label_1:
  callee_2c07b4_0033057c(((void *) source) + 8);

  return;
}
