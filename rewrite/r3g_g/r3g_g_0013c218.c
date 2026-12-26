/* GT PSP EBOOT 0x0013c218 - leaf helper */
#include "r3g_g.h"

void r3g_g_0013c218(R4uObj_0013c218_value *value, R4uObj_0013c218_value2 *value2, u8 value3)
{
  R4uObj_0013c218_tmp *tmp;
  s8 byte;
  tmp = GT_LOAD_P(void, value->f_8);
  byte = tmp->f_3;
  if (byte == '\x02')
  {
    tmp->f_4 = 0;
  }
  else
    if (byte == '\x04')
  {
    tmp->f_4 = value2->f_1;
  }
  else
  {
    if (byte != '\0')
    {
      byte = value2->f_b;
      goto label_1;
    }
    tmp->f_4 = value2->f_1;
  }
  byte = value2->f_b;
  label_1:
  r3g_callee_00154b94(value, byte != '\0');

  r3g_callee_00157b58(value, value3);
  return;
}
