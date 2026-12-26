/* GT PSP EBOOT 0x00165380 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00165380(s32 value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  FUN_003304e0(gen_arru8_004eff18);
  for (; value != 0; value = FUN_00161ce0(value))
  {
    FUN_0016201c(value, value2);
  }

  return FUN_0033057c(gen_arru8_004eff18);
}
