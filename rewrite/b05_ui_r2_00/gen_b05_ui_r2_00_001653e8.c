/* GT PSP EBOOT 0x001653e8 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_001653e8(Arg0Object_d4ae63 *value)
{
  u32 word;
  FUN_003304e0(gen_arru8_004efef0);
  word = value->u32_e0;
  FUN_0033057c(gen_arru8_004efef0);
  return (word & 7) >> 2;
}
