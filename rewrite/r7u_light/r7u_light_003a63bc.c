/* GT PSP EBOOT 0x003a63bc - leaf helper */
#include "r7u_light.h"

u32 r7u_light_003a63bc(R7uObj_003a63bc_value *value, u32 value2)
{
  u32 tmp;
  if (value->f_110 == 0)
  {
    return 0;
  }
  tmp = r7u_callee_00084578(value->f_110, value2);
  return tmp;
}
