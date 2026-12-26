/* GT PSP EBOOT 0x000f38cc - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f38cc(float value, float fvalue2, float fvalue3)
{
  float value_f;
  (void) value;
  value_f = (float) FUN_000f3878(value, fvalue2);
  for (fvalue2 = GenAddF(fvalue2, GenMulF(value_f, fvalue3)); fvalue2 < 0.0f; fvalue2 = GenAddF(fvalue2, 360.0f))
  {
  }

  for (; 360.0f < fvalue2; fvalue2 = GenSubF(fvalue2, 360.0f))
  {
  }

  return;
}
