/* GT PSP EBOOT 0x0008d650 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008d650(GenObj_front_08_arg0_f0205c *object)
{
  s8 state;
  if (object->f_0 != 0)
  {
    if (object->f_a4 == 0)
    {
      state = object->f_ad;
    }
    else
    {
      object->f_0 = object->f_a4;
      object->f_a4 = 0;
      object->f_4 = object->f_a8;
      object->f_a8 = 0;
      state = object->f_ad;
    }
    if (state == '\0')
    {
      object->f_10 = 0;
    }
    else
    {
      gen_callee_8940b3_00331254(object->f_0);
      object->f_ad_u8 = 0;
      object->f_10 = 0;
    }
    object->f_0 = 0;
    object->f_4 = 0;
    object->f_11 = 0;
  }
  return;
}
