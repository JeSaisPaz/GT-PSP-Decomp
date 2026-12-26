/* GT PSP EBOOT 0x002e7970 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e7970(s32 value, s32 value2)
{
  if ((-1) < value)
  {
    if (value2 == 0)
    {
      sceKernelResumeThread(value);
    }
    else
    {
      sceKernelSuspendThread(value);
    }
  }
  return;
}
