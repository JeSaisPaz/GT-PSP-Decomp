/* GT PSP EBOOT 0x00141f2c - leaf helper */
#include "r3g_g.h"

float r3g_g_00141f2c(void *object1, u32 value2)
{
  float fval;
  fval = (float) r3g_callee_00141ef8(object1, value2);
  if (r3g_data_0056550c == 1)
  {
    fval = fval * 0.625f;
  }
  return fval;
}
