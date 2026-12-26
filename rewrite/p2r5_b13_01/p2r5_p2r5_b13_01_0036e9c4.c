/* GT PSP EBOOT 0x0036e9c4 - leaf helper */
#include "p2r5_b13_01.h"
void p2r5_p2r5_b13_01_0036e9c4(void *value, s32 value2, u32 value3)
{
  if (value2 < 0x133)
  {
    if (gen_arru8_0056ebb4[value2] == '\x04')
    {
      *(GT_LOAD_P(u32, *((GT_PTR32(u32) *) ((value2 * 4) + value)))) = value3;
      return;
    }
  }
  FUN_00373b04();
}
