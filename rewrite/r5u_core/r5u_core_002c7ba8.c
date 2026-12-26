/* GT PSP EBOOT 0x002c7ba8 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c7ba8(s32 value)
{
  u32 result;
  r5u_callee3_00330888(value + 0xa8);
  result = sceUtilityNetconfShutdownStart();
  r5u_callee3_00330b24(value + 0xa8);
  return (result >> 0x1f) ^ 1;
}
