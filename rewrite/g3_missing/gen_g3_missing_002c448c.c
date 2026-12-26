/* GT PSP EBOOT 0x002c448c - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_002c448c(void)
{
  u32 result;
  while (gen_u8_004fbf99 != '\0')
  {
    sceKernelDelayThread_0032a2b8(0x18d86);
    result = FUN_00330dc0();
    FUN_002d0f1c(result);
  }

  return;
}
