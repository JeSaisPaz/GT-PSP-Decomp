/* GT PSP EBOOT 0x001bdfdc - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bdfdc(float fvalue, float fvalue2, float *object3, float *object4)
{
  float value_f;
  if ((*object3) != (*object4))
  {
    value_f = GenAddF(*object3, GenMulF(fvalue, fvalue2));
    *object3 = value_f;
    if (GenAbsF(GenSubF(*object4, value_f)) <= GenAbsF(GenMulF(fvalue, fvalue2)))
    {
      *object3 = *object4;
    }
  }
  return;
}
