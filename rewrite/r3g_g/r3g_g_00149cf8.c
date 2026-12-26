/* GT PSP EBOOT 0x00149cf8 - leaf helper */
#include "r3g_g.h"

u32 r3g_g_00149cf8(R4uObj_00149cf8_value *value, s32 value2, u32 value3, u32 value4)
{
  R4uObj_00149cf8_tmp *tmp;
  u32 tmp2;
  if ((value2 < value->f_8) && ((tmp = r3g_callee_00148f40(value, value2), tmp->f_4 != 0)))
  {
    tmp = r3g_callee_00148ff8(value, value2);
    tmp2 = tmp->f_c;
    r3g_callee_0013dd74(tmp2, value4, value3, 0);
    r3g_callee_0013e548(tmp2, value3, 0);
    tmp2 = 1;
  }
  else
  {
    tmp2 = 0;
  }
  return tmp2;
}
