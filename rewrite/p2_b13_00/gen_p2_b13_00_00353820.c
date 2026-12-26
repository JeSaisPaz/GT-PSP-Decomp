/* GT PSP EBOOT 0x00353820 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00353820(s32 value, s32 value2, u32 value3)
{
  u32 index;
  if (value2 == 1)
  {
    index = 0x90;
  }
  else if (value2 == 0)
  {
    index = 0x8f;
  }
  else if (value2 == 4)
  {
    index = 0x91;
  }
  else
  {
    return;
  }
  FUN_003537d0(gen_arru8_00568e00, index, value + (-0x65), value3);
}
