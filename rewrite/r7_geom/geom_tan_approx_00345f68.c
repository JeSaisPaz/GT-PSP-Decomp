/* GT PSP EBOOT 0x00345f68 - tangent approximation */
#include "r7_geom.h"

float geom_tan_approx_00345f68(float x)
{
  float rem, xx, term;
  if (0.0f < x) {
    x = x + (((float)((s32)((x + 1.5707964f) * 0.31830987f))) * (-3.1415927f));
  } else {
    x = -((-x) + (((float)((s32)(((-x) + 1.5707964f) * 0.31830987f))) * (-3.1415927f)));
  }
  rem = 1.5707964f - x;
  xx = rem * rem;
  if (x <= 0.7853982f) {
    xx = x * x;
    if (-0.7853982f <= x) {
      term = (xx * (x * xx)) * 0.0010751549f;
      return (x + (term + ((x * xx) * (-0.11136144f)))) / ((((xx * xx) * 0.015973393f) + (xx * (-0.44469476f))) + 1.0f);
    }
    x = (-1.5707964f) - x;
    xx = x * x;
    return (((xx * (-0.44469476f)) + 1.0f) + ((xx * xx) * 0.015973393f)) / ((x + ((x * xx) * (-0.11136144f))) + (((xx * (x * xx)) * 0.0010751549f)));
  }
  return (((xx * (-0.44469476f)) + 1.0f) + ((xx * xx) * 0.015973393f)) / ((rem + ((rem * xx) * (-0.11136144f))) + (((xx * (rem * xx)) * 0.0010751549f)));
}
