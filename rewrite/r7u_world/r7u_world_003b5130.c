/* GT PSP EBOOT 0x003b5130 - leaf helper */
#include "r7u_world.h"

float r7u_world_003b5130(float fvalue, float fvalue2, void *object3)
{
  u32 tmp;
  float fval;
  tmp = r7u_callee_0031ad60(object3);
  fvalue2 = fvalue2 - fvalue;
  fval = (float) r7u_callee_0031aff8(tmp);
  return fvalue + (fval * fvalue2);
}
