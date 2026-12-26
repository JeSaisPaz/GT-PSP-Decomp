/* GT PSP EBOOT 0x00161be8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00161be8(float fvalue, Arg1Object_ea30a1 *value2)
{
  if (value2->f32_70 != fvalue)
  {
    value2->f32_70 = fvalue;
    value2->u32_e4 = value2->u32_e4 | 4;
  }
  return;
}
