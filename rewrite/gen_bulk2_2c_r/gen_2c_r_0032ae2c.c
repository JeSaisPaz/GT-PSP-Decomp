/* GT PSP EBOOT 0x0032ae2c - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032ae2c(GenObj_2c_r_arg0_9f6c31 *object)
{
  if (object->f_0 == 1)
  {
    if (object->f_10 != 0)
    {
      gen_callee_004768d0(object->f_10, 0, 0, 0, 0);
      gen_callee_004768c8(object->f_10);
      return;
    }
  }
  else
    if (object->f_0 == 2)
  {
    if (((s8) object->f_4) == '\0')
    {
      object->f_4_u8 = 0;
    }
    else
    {
      gen_callee_004771e0(object->f_c);
      object->f_4_u8 = 0;
    }
  }
  return;
}
