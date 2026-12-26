/* GT PSP EBOOT 0x00363c24 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_00363c24(float value, float *object2, float *object3)
{
  float fvalue;
  float fvalue2;
  fvalue = gen_callee_00362524(value);
  *object2 = fvalue;
  fvalue2 = gen_callee_003622c4(value);
  *object3 = fvalue2;
  return fvalue2;
}
