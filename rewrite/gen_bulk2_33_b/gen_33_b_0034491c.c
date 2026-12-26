/* GT PSP EBOOT 0x0034491c - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_0034491c(GenObj_33_b_arg0_31e67e *object, s32 value2)
{
  if (object->f_0 != 0)
  {
    object->f_0 = value2 + object->f_0;
  }
  if (object->f_4 != 0)
  {
    object->f_4 = value2 + object->f_4;
  }
  return;
}
