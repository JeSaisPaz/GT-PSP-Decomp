/* GT PSP EBOOT 0x001b7270 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b7270(void)
{
  u32 result;
  result = FUN_001b723c();
  return FUN_001c0fd4(result);
}
