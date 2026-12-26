/* GT PSP EBOOT 0x00140100 - leaf helper */
#include "r3g_g.h"

void r3g_00140100(void *value, u32 value2, u32 value3, s32 value4)
{
  void *tmp;
  tmp = r3g_callee_00140a70();
  r3g_callee_001426a0(tmp, value4, value4 != (-1));
  r3g_callee_00153478(value2, 0x7f, value4, r3g_str_0049e298);
  r3g_callee_0013e6c4(value, value2, 0, 0, 0x7f, tmp, value3);
  return;
}
