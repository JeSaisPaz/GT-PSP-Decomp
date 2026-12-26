/* GT PSP EBOOT 0x001bbc50 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bbc50(u8 *value, u32 *object2)
{
  FUN_003304e0(value + 0x2b0);
  if (((void *) (value + 0x264)) != object2)
  {
    FUN_8cdc_00257ad8(value + 0x264, *object2);
  }
  FUN_0033057c(value + 0x2b0);
  return;
}
