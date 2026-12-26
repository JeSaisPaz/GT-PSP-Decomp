/* GT PSP EBOOT 0x003a641c - leaf helper */
#include "r7u_light.h"

u32 r7u_light_003a641c(R7uObj_003a641c_value *value)
{
  u32 tmp;
  if (value->f_118 == 0)
  {
    return 0;
  }
  tmp = r7u_callee_000f5538(value->f_118);
  return tmp;
}
