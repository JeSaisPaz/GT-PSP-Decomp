/* GT PSP EBOOT 0x003a63dc - leaf helper */
#include "r7u_light.h"

u32 r7u_light_003a63dc(R7uObj_003a63dc_value *value, u32 value2)
{
  u32 tmp;
  if (value->f_114 == 0)
  {
    return 0;
  }
  tmp = r7u_callee_000842c0(value->f_114, value2);
  return tmp;
}
