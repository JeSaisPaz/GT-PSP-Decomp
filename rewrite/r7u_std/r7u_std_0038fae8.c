/* GT PSP EBOOT 0x0038fae8 - leaf helper */
#include "r7u_std.h"

void *r7u_std_0038fae8(R7uObj_0038fae8_value *value, R7uObj_0038fae8_object2 *object2)
{
  void *tmp;
  R7uObj_0038fae8_tmp2 *tmp2;
  void *tmp3;
  tmp3 = ((u8 *) value) + 4;
  if (GT_LOAD_P(void, value->f_8) != 0)
  {
    tmp2 = GT_LOAD_P(void, value->f_8);
    do
    {
      if (tmp2->f_10 < object2->f_0)
      {
        tmp = GT_LOAD_P(void, tmp2->f_c);
      }
      else
      {
        tmp = GT_LOAD_P(void, tmp2->f_8);
        tmp3 = tmp2;
      }
      tmp2 = tmp;
    }
    while (tmp != 0);
  }
  return tmp3;
}
