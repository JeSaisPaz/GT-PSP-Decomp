/* GT PSP EBOOT 0x0034b678 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034b678(GenObj_33_c_arg1_c76783 *object, GenObj_33_c_arg1_c76783 *object2, GenObj_33_c_arg1_c76783 *object3)
{
  float fvalue;
  if (object2->f_0 != 0.0f)
  {
    object->f_0 = -object2->f_4;
    fvalue = object2->f_0;
    object->f_8 = 0.0f;
    object->f_4 = fvalue;
    return;
  }
  if (object2->f_4 != 0.0f)
  {
    object->f_0 = 0.0f;
    object->f_4 = -object2->f_8;
    object->f_8 = object2->f_4;
    return;
  }
  if (object2->f_8 == 0.0f)
  {
    object->f_0 = object3->f_0;
    object->f_4 = object3->f_4;
    object->f_8 = object3->f_8;
    return;
  }
  object->f_0 = object2->f_8;
  object->f_4 = 0.0f;
  object->f_8 = -object2->f_0;
  return;
}
