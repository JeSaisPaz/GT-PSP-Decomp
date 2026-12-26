/* GT PSP EBOOT 0x002f5818 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f5818(GenObj_2c_g_arg0_2783e4 *object, void *value2)
{
  gen_callee_0043d934(value2, ((void *) object) + 0xc);
  gen_callee_0043d934(value2, ((void *) object) + 0x18);
  gen_callee_0043d83c(value2, ((void *) object) + 0x28);
  gen_callee_0043d7d4(value2, &object->f_2c);
  if (object->f_2c != 0)
  {
    gen_callee_002f5794(object->f_2c, value2, 1);
  }
  if ((object->f_0 & 0x400) != 0)
  {
    object->f_0 = object->f_0 & 0xfffffeff;
  }
  return;
}
