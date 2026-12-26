/* GT PSP EBOOT 0x00165330 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00165330(Arg0Object_d4ae63 *value)
{
  u32 word;
  FUN_003304e0(gen_arru8_004eff18);
  word = value->u32_e0;
  FUN_0033057c(gen_arru8_004eff18);
  return (word & 3) >> 1;
}
