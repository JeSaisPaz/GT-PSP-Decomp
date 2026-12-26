/* GT PSP EBOOT 0x00346430 - leaf helper */
#include "gen_bulk2_33_b.h"

float gen_33_b_00346430(float fvalue, float fvalue2)
{
  float fvalue3;
  float fvalue4;
  float fvalue5;
  if ((1.1754944e-38f <= GenAbsF(fvalue2)) || (1.1754944e-38f <= GenAbsF(fvalue)))
  {
    fvalue4 = fvalue < 0.0f;
    if (fvalue4)
    {
      fvalue = -fvalue;
    }
    fvalue3 = fvalue2 < 0.0f;
    if (fvalue3)
    {
      fvalue2 = -fvalue2;
    }
    if (fvalue < fvalue2)
    {
      fvalue5 = fvalue / fvalue2;
    }
    else
    {
      fvalue5 = fvalue2 / fvalue;
    }
    fvalue5 = (float) gen_callee_00346198(fvalue5);
    if (fvalue >= fvalue2)
    {
      fvalue5 = 1.5707964f - fvalue5;
    }
    if (fvalue3)
    {
      fvalue5 = 3.1415927f - fvalue5;
    }
    if (fvalue4)
    {
      fvalue5 = -fvalue5;
    }
  }
  else
  {
    fvalue5 = 0.0f;
  }
  return fvalue5;
}
