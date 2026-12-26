/* GT PSP EBOOT 0x00164e00 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00164e00(s32 value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  FUN_003304e0(gen_arru8_004efef0);
  for (; value != 0; value = FUN_00161ce0(value))
  {
    FUN_00162074(value, value2);
  }

  FUN_0033057c(gen_arru8_004efef0);
  return;
}
