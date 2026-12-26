/* GT PSP EBOOT 0x001780e4 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_001780e4(s32 value, u32 value2)
{
  FUN_5ca4_003304e0(value + 0x20);
  FUN_003ea82c(value + 0x18, value2);
  FUN_5ca4_0033057c(value + 0x20);
  return;
}
