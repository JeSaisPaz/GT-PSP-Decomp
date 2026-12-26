/* GT PSP EBOOT 0x0038fd3c - leaf helper */
#include "r7u_std.h"

void r7u_std_0038fd3c(u32 value, R7uObj_0038fd3c_value2 *value2)
{
  void *tmp;
  while (value2 != 0)
  {
    r7u_std_0038fd3c(value, GT_LOAD_P(void, value2->f_c));
    tmp = GT_LOAD_P(void, value2->f_8);
    r7u_callee_00331254(value2);
    value2 = tmp;
  }

  return;
}
