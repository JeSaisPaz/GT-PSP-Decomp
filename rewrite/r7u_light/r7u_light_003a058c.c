/* GT PSP EBOOT 0x003a058c - leaf helper */
#include "r7u_light.h"

void r7u_light_003a058c(u32 value, void *value2, u32 value3, float fvalue4)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  r7u_callee_0007c980(value2, gt_u32_from_ptr(value2), value3, fvalue4);
  r7u_callee2_00360654(value2);
  return;
}
