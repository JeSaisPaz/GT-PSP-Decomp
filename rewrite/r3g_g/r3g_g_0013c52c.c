/* GT PSP EBOOT 0x0013c52c - leaf helper */
#include "r3g_g.h"

void r3g_g_0013c52c(R4uObj_0013c52c_value *value, R4uObj_0013c52c_value2 *value2)
{
  s8 byte;
  u32 tmp;
  R4uObj_0013c52c_tmp2 *tmp2;
  byte = value2->f_4;
  tmp2 = GT_LOAD_P(void, value->f_8);
  tmp = 2;
  if (byte != '\x02')
  {
    if (byte < '\x03')
    {
      tmp = 0;
      if (byte != '\0')
      {
        tmp = 1;
      }
    }
    else
    {
      tmp = 3;
      if ((byte != '\x03') && ((tmp = 4, byte != '\x04')))
      {
        tmp = 1;
      }
    }
  }
  r3g_callee_0014e5d4(value, tmp);
  tmp2->f_b = value2->f_d;
  return;
}
