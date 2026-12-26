/* GT PSP EBOOT 0x00324e38 - leaf helper */
#include "gen_bulk2_2c_p.h"

GenObj_2c_p_arg4_e46b3d *gen_2c_p_00324e38(float fvalue, float fvalue2, float fvalue3, float fvalue4, GenObj_2c_p_arg4_e46b3d *object5)
{
  float fvalue5;
  fvalue5 = (float) gen_callee_00324e04((fvalue - object5->f_8) - fvalue3, fvalue4 - fvalue3, 1);
  object5->f_0 = object5->f_0 + ((fvalue3 + fvalue5) * fvalue2);
  return object5;
}
