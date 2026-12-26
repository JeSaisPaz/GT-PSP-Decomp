/* GT PSP EBOOT 0x003a1fa0 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a1fa0(R7uObj_003a1fa0_value *value, u32 value2, R7uCode object3)
{
  u8 *tmp;
  if ((value->f_e & 1) == 0)
  {
    tmp = r7u_callee_002f402c(value);
    ((R7uFn_void_u32_vp) object3)(value2, tmp);
    return;
  }
  return;
}
