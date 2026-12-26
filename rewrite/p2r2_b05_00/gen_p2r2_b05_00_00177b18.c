/* GT PSP EBOOT 0x00177b18 - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_00177b18(s32 value, u32 value2)
{
  FUN_5ca4_003304e0(value + 0x20);
  FUN_003ea778(value + 0x18, value2);
  return FUN_5ca4_0033057c(value + 0x20);
}
