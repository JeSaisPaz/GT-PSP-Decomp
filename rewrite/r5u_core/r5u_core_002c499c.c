/* GT PSP EBOOT 0x002c499c - leaf helper */
#include "r5u_core.h"

void r5u_core_002c499c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      r5u_callee_003304b0(r5u_arru8_004fbf6c);
      r5u_callee_0032ae10(r5u_arru32_004fbf58, 2, 0x300);
      r5u_callee_0032ae10(r5u_arru32_004fbf44, 2, 0x301);
      r5u_callee_0032ae10(r5u_arru32_004fbf30, 2, 0x302);
      r5u_callee_002d054c(r5u_arru8_004fbe40);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex(r5u_arru8_004fbf6c);
    return;
  }
  return;
}
