/* GT PSP EBOOT 0x00345d98 - acos approximation */
#include "r7_geom.h"

float geom_acos_approx_00345d98(float x)
{
  float absx;
  float sq;
  float result;
  absx = r7_absf(x);
  result = 1.5707964f;
  sq = x * x;
  if (absx <= 0.5f)
  {
    result = x * ((sq * ((sq * ((sq * ((sq * ((sq * ((sq * ((sq * 0.034955885f) + 0.0072197597f)) + 0.024713073f)) + 0.030091915f)) + 0.044662066f)) + 0.07499938f)) + 0.16666667f)) + 1.0f);
  }
  else
  {
    sq = r7_sqrtf((1.0f - absx) * 0.5f);
    if (absx <= 1.0f)
    {
      absx = sq * sq;
      result = (((sq * ((absx * ((absx * ((absx * ((absx * ((absx * ((absx * ((absx * 0.034955885f) + 0.0072197597f)) + 0.024713073f)) + 0.030091915f)) + 0.044662066f)) + 0.07499938f)) + 0.16666667f)) + 1.0f)) * (-2.0f)) + 0.7853982f) + 0.7853982f;
    }
    if (x < 0.0f)
    {
      result = -result;
    }
  }
  return result;
}
