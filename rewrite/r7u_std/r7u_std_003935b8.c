/* GT PSP EBOOT 0x003935b8 - leaf helper */
#include "r7u_std.h"

void r7u_std_003935b8(R7uObj_003935b8_value *value)
{
  s32 tmp;
  void *tmp2;
  tmp2 = GT_LOAD_P(void, value->f_8);
  if (tmp2 != 0)
  {
    r7u_callee_002f371c(tmp2, value->f_10);
    tmp = r7u_callee_002f2d14(tmp2);
    if (tmp == 0)
    {
      r7u_callee_002f3b0c(tmp2, 0xffffffff);
      return;
    }
  }
  return;
}
