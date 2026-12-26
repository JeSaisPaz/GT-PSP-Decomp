/* GT PSP EBOOT 0x001ca6f0 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001ca6f0(u32 value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  FUN_003304e0(gen_arru8_004f1134);
  FUN_001ca694(value, value2, value3);
  FUN_0033057c(gen_arru8_004f1134);
  return;
}
