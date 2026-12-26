/* GT PSP EBOOT 0x00345d7c - square root clamped at zero */
#include "r7_geom.h"

float geom_sqrt_nonneg_00345d7c(float x)
{
  float result;
  result = 0.0f;
  if (0.0f <= x)
  {
    result = r7_sqrtf(x);
  }
  return result;
}
