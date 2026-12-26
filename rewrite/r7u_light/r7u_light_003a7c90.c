/* GT PSP EBOOT 0x003a7c90 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7c90(u32 value, u32 value2, u32 value3)
{
  r7u_callee_00090cc8(value, (value3 & 0xff) - (value2 & 0xff));
  return;
}
