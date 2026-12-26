/* GT PSP EBOOT 0x001ba928 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001ba928(s32 value, s32 value2)
{
  FUN_001ddf4c(value, value2);
  if (value2 == 0)
  {
    return;
  }
  FUN_00215ae4(value + 0x22c, value2 + 0x22c);
  return;
}
