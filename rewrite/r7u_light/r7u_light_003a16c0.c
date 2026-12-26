/* GT PSP EBOOT 0x003a16c0 - leaf helper */
#include "r7u_light.h"

s32 r7u_light_003a16c0(R7uObj_003a16c0_value *value)
{
  return ((value->f_54 - value->f_50) >> 2) / 3;
}
