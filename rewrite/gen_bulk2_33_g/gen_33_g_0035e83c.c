/* GT PSP EBOOT 0x0035e83c - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_0035e83c(GenObj_33_g_arg0_9266ff *value, u32 value2, s32 value3, GenObj_33_g_arg0_9266ff *value4, s32 value5, GenObj_33_g_arg0_9266ff *value6, s32 value7, GenObj_33_g_arg7_570bc0 *object8)
{
  s32 state;
  (void) value2;
  if (value5 == value7)
  {
    if (value->f_4 == value6->f_4)
    {
      object8->f_8 = value3;
      return 0;
    }
    state = value4->f_4;
  }
  else
  {
    state = value4->f_4;
  }
  if (value->f_4 == state)
  {
    object8->f_c = 1;
    object8->f_0 = value5;
    object8->f_4 = value3;
    return 0;
  }
  return 0;
}
