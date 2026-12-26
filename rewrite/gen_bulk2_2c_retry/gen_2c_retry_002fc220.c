/* GT PSP EBOOT 0x002fc220 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fc220(GenObj_2c_retry_arg0_f76b5f *object, float fvalue2)
{
  object->f_10 = object->f_0;
  object->f_14 = object->f_4;
  object->f_18 = object->f_8;
  object->f_1c = object->f_c;
  object->f_2c = object->f_20;
  object->f_30 = object->f_24;
  object->f_34 = object->f_28;
  object->f_e2 = object->f_e2 | 0x2000;
  gen_callee_e59540_002fad50(object, object, &object->f_20, fvalue2);
  gen_callee_2838ca_002faa88(object);
  gen_callee_98dd79_002fbcf4(object);
  return;
}
