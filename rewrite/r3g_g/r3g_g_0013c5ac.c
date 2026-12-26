/* GT PSP EBOOT 0x0013c5ac - leaf helper */
#include "r3g_g.h"

void r3g_g_0013c5ac(void *value, u32 value2, u32 value3)
{
  r3g_callee_0013c52c(value, gt_ptr_from_u32(value2));
  r3g_callee_0013c328(value, value2, value3);
  r3g_callee_0013c290(value, value2);
  r3g_callee_0013c218(value, value2, 1);
  return;
}
