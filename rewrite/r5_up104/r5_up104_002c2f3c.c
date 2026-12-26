/* GT PSP EBOOT 0x002c2f3c - leaf helper */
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

float r5_up104_002c2f3c(float fvalue, GenObj_up104_arg1_72ef37 *source)
{
  float fvalue2;
  float fvalue3;
  if (0.0f < source->f_55c)
  {
    fvalue3 = GenAddF(source->f_558, GenMulF(source->f_55c, fvalue));
    source->f_558 = fvalue3;
    if (1.0f <= fvalue3)
    {
      fvalue3 = 1.0f;
      source->f_55c_u32 = GenBitsF32((u32) 0);
      source->f_558 = GenBitsF32((u32) 0x3f800000);
    }
  }
  else
    if (0.0f < source->f_560)
  {
    fvalue3 = GenSubF(source->f_558, GenMulF(source->f_560, fvalue));
    source->f_558 = fvalue3;
    if (fvalue3 <= 0.0f)
    {
      fvalue3 = 0.0f;
      source->f_560_u32 = GenBitsF32((u32) 0);
      source->f_558 = GenBitsF32((u32) 0);
      source->f_566 = 0;
      fvalue2 = source->f_554;
      goto label_1;
    }
  }
  else
  {
    fvalue3 = source->f_558;
  }
  fvalue2 = source->f_554;
  label_1:
  return GenMulF(GenMulF(source->f_550, fvalue2), fvalue3);

}
