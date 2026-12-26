/* GT PSP EBOOT 0x002f5794 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f5794(GenObj_2c_g_arg0_839ba7 *value, GenObj_2c_g_arg1_b293d0 *object2, s8 value3)
{
  gen_callee_002f5784(value, object2);
  if (value3 != '\0')
  {
    gen_callee_0043d99c(object2, &value->f_30);
    if (value->f_30 != 0)
    {
      gen_callee_0034f79c(object2->f_0, value->f_30, object2->f_4, object2->f_8, object2->f_c);
      return;
    }
  }
  return;
}
