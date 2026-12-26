/* GT PSP EBOOT 0x002f0f34 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f0f34(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_003304b0(gen_arru8_005430c4);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex(gen_arru8_005430c4);
    return;
  }
  return;
}
