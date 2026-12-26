/* GT PSP EBOOT 0x003a7cb0 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7cb0(u32 value, s16 value2, s16 value3)
{
  r7u_callee_00090cc8(value, (s32) ((s16) (value3 - value2)));
  return;
}
