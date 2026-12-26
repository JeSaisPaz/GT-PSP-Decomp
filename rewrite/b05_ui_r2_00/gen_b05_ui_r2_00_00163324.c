/* GT PSP EBOOT 0x00163324 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00163324(u32 value, u8 *object2, u8 *object3)
{
  u8 result;
  if (object2 != 0)
  {
    result = FUN_0016316c(value);
    *object2 = result;
  }
  if (object3 != 0)
  {
    result = FUN_001631b4(value);
    *object3 = result;
  }
  return;
}
