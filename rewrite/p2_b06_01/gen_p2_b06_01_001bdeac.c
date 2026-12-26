/* GT PSP EBOOT 0x001bdeac - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bdeac(float fvalue, float *object2, float *object3)
{
  float value_f;
  value_f = *object2;
  if (value_f != (*object3))
  {
    value_f = GenAddF(value_f, GenMulF(GenSubF(*object3, value_f), fvalue));
    *object2 = value_f;
    if (GenAbsF(GenSubF(value_f, *object3)) < 0.01f)
    {
      *object2 = *object3;
    }
  }
  return;
}
