/* GT PSP EBOOT 0x00161c14 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00161c14(float fvalue, Arg1Object_8b2709 *value2)
{
  if (value2->f32_74 != fvalue)
  {
    value2->f32_74 = fvalue;
    value2->u32_e4 = value2->u32_e4 | 4;
  }
  return;
}
