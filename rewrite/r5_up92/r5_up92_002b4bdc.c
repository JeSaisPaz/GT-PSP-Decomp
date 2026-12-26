/* GT PSP EBOOT 0x002b4bdc - leaf helper */
#include "r5_up92.h"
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

void r5_up92_002b4bdc(float fvalue, GenObj_up92_arg1_dcc0bc *object2)
{
  float fvalue2;
  float fvalue3;
  fvalue3 = object2->f_0;
  fvalue2 = object2->f_4;
  if (0.0f <= GenSubF(fvalue2, fvalue3))
  {
    fvalue3 = GenAddF(fvalue3, GenMulF(fvalue, object2->f_8));
    object2->f_0 = fvalue3;
    if (fvalue2 <= fvalue3)
    {
      fvalue3 = fvalue2;
    }
  }
  else
  {
    fvalue3 = GenSubF(fvalue3, GenMulF(object2->f_c, fvalue));
    object2->f_0 = fvalue3;
    if (fvalue3 < fvalue2)
    {
      fvalue3 = fvalue2;
    }
  }
  object2->f_0 = fvalue3;
  return;
}
