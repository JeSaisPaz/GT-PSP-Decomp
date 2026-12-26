/* GT PSP EBOOT 0x00164850 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00164850(Arg0Object_d4ae63 *value, u32 value2)
{
  do
  {
    FUN_00162050(value, (u8)(value2 & 0xffu));
    if ((value->u32_e0 & 0x1000) == 0)
    {
      return;
    }
    value = FUN_91c7_00161ce0(value);
  }
  while (value != 0);
  return;
}
