/* GT PSP EBOOT 0x00315538 - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_arg0_de335a *gen_2c_l_00315538(GenObj_2c_l_arg0_de335a *object, GenObj_2c_l_arg1_31e67e *object2, void *value3, u32 value4)
{
  if ((object2->f_0 == 0) || (value3 == 0))
  {
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  else
  {
    gen_callee_003154e0(object, object2->f_0, object2->f_4, value3, value4);
  }
  return object;
}
