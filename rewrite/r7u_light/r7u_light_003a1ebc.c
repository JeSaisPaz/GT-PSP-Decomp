/* GT PSP EBOOT 0x003a1ebc - leaf helper */
#include "r7u_light.h"

u32 r7u_light_003a1ebc(R7uObj_003a1ebc_value *value, float fvalue2)
{
  (void) fvalue2;
  u32 tmp;
  if ((value->f_14 & 1) == 0)
  {
    tmp = r7u_callee_002f426c(fvalue2);
    return tmp;
  }
  return value->f_10;
}
