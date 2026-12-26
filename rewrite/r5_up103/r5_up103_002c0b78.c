/* GT PSP EBOOT 0x002c0b78 - leaf helper */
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

float r5_up103_002c0b78(float fvalue, GenObj_up103_arg1_af44b5 *source)
{
  float fvalue2;
  float fvalue3;
  if (0.0f < source->f_25a8)
  {
    fvalue3 = GenAddF(source->f_25a0, GenMulF(source->f_25a8, fvalue));
    source->f_25a0 = fvalue3;
    if (1.0f <= fvalue3)
    {
      fvalue3 = 1.0f;
      source->f_25a8_u32 = GenBitsF32((u32) 0);
      source->f_25a0 = GenBitsF32((u32) 0x3f800000);
    }
  }
  else
    if (0.0f < source->f_25ac)
  {
    fvalue3 = GenSubF(source->f_25a0, GenMulF(source->f_25ac, fvalue));
    source->f_25a0 = fvalue3;
    if (fvalue3 <= 0.0f)
    {
      fvalue3 = 0.0f;
      source->f_25ac_u32 = GenBitsF32((u32) 0);
      source->f_25a0 = GenBitsF32((u32) 0);
      source->f_25b2 = 0;
      fvalue2 = source->f_2598;
      goto label_1;
    }
  }
  else
  {
    fvalue3 = source->f_25a0;
  }
  fvalue2 = source->f_2598;
  label_1:
  return GenMulF(GenMulF(GenMulF(fvalue2, source->f_259c), fvalue3), source->f_25a4);

}
