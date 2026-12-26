/* GT PSP EBOOT 0x002f0df4 - leaf helper */
#include "gen_bulk2_2c_f.h"

GenObj_2c_f_arg0_92d46e *gen_2c_f_002f0df4(GenObj_2c_f_arg0_92d46e *object, s32 value2, s32 value3)
{
  if (value2 == 0)
  {
    value2 = gen_callee_002f6a04();
  }
  if (value3 == 0)
  {
    value3 = gen_callee_002f6a1c();
  }
  object->f_8 = value2;
  object->f_c = value3;
  object->f_30 = -1;
  object->f_0 = value2;
  object->f_4 = value3;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  object->f_20 = 0;
  object->f_24 = 0;
  object->f_28 = 0;
  object->f_2c = 0;
  object->f_2d = 0;
  object->f_2e = 0;
  return object;
}
