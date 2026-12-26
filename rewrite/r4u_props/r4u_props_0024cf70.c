/* GT PSP EBOOT 0x0024cf70 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024cf70(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      r4u_callee_003304b0(r4u_arru8_004f2d34);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex(r4u_arru8_004f2d34);
    return;
  }
  return;
}
