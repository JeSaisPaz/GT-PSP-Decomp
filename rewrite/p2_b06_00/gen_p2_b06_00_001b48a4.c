/* GT PSP EBOOT 0x001b48a4 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b48a4(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f0c2c);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f0c2c);
    return;
  }
  return;
}
