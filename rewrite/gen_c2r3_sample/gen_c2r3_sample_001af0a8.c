/* GT PSP EBOOT 0x001af0a8 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_c2r3_sample_arg2_dcc0bc *gen_c2r3_sample_001af0a8(float fvalue, GenObj_c2r3_sample_arg2_dcc0bc *object2, GenObj_c2r3_sample_arg2_dcc0bc *object3)
{
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue3 = object3->f_8;
  fvalue2 = object3->f_c;
  fvalue4 = fvalue3 * fvalue;
  fvalue = fvalue * fvalue2;
  fvalue6 = object3->f_0;
  fvalue5 = object3->f_4;
  object2->f_8 = fvalue4;
  object2->f_c = fvalue;
  object2->f_0 = ((fvalue3 - fvalue4) * 0.5f) + fvalue6;
  object2->f_4 = ((fvalue2 - fvalue) * 0.5f) + fvalue5;
  return object2;
}
