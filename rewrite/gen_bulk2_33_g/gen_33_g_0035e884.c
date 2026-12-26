/* GT PSP EBOOT 0x0035e884 - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_0035e884(GenObj_33_g_arg0_9266ff *value, GenObj_33_g_arg0_9266ff *value2, u32 value3, GenObj_33_g_arg3_3effcb *object4)
{
  if (value->f_4 == value2->f_4)
  {
    object4->f_4 = 6;
    object4->f_c = 8;
    object4->f_0 = value3;
    return 1;
  }
  return 0;
}
