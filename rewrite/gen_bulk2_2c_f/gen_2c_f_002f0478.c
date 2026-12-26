/* GT PSP EBOOT 0x002f0478 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f0478(float fvalue, GenObj_2c_f_arg1_9a995e *value2, GenObj_2c_f_arg2_25a795 *value3)
{
  gen_callee_0034cd70(value3);
  gen_callee_002f03b4(value2, ((void *) value3) + 0x30);
  gen_callee_002f03ec(value2, ((void *) value3) + 0x10);
  gen_callee_002f030c(value2->f_14 - (value3->f_20 * fvalue), value2->f_18 - (fvalue * value3->f_24), value2->f_1c - (fvalue * value3->f_28), value2);
  return;
}
