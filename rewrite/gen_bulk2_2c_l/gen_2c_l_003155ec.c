/* GT PSP EBOOT 0x003155ec - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_arg0_de335a *gen_2c_l_003155ec(GenObj_2c_l_arg0_de335a *object, GenObj_2c_l_arg1_31e67e *object2, void *value3, u32 value4)
{
  GenFrame_003155ec frame;
  if ((object2->f_0 == 0) || (value3 == 0))
  {
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  else
  {
    gen_callee_003154e0(frame.f_20, object2->f_0, object2->f_4, value3, value4);
    gen_callee3_00314a58(object, frame.f_20);
    gen_callee2_00314a98(frame.f_20);
  }
  return object;
}
