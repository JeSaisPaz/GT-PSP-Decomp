/* GT PSP EBOOT 0x001c7f78 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c7f78(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f0f40);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f0f40);
    return;
  }
  return;
}
