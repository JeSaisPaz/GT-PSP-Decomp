/* GT PSP EBOOT 0x0038fab0 - leaf helper */
#include "r7u_std.h"

void *r7u_std_0038fab0(R7uObj_0038fab0_value *value, R7uObj_0038fab0_object2 *object2)
{
  void *tmp;
  R7uObj_0038fab0_tmp2 *tmp2;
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
