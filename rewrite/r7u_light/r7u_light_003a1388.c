/* GT PSP EBOOT 0x003a1388 - leaf helper */
#include "r7u_light.h"

s32 r7u_light_003a1388(R7uObj_003a1388_value *value)
{
  s32 tmp;
  tmp = value->f_50;
  if (((value->f_54 - tmp) >> 2) == 0)
  {
    tmp = 0;
  }
  return tmp;
}
