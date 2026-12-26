/* GT PSP EBOOT 0x000636b0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_06_000636b0(float fvalue, float fvalue2, float fvalue3)
{
  fvalue = GenSubF(fvalue, fvalue2);
  if (GenMulF(fvalue3, 0.5f) < fvalue)
  {
    fvalue = GenSubF(fvalue, fvalue3);
  }
  else
    if (fvalue < GenNegF(GenMulF(fvalue3, 0.5f)))
  {
    fvalue = GenAddF(fvalue, fvalue3);
  }
  return fvalue;
}
