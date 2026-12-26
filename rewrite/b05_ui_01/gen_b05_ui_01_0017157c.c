/* GT PSP EBOOT 0x0017157c - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0017157c(s32 value, s32 value2)
{
  FUN_001d4974(value, value2);
  if ((value2 == 0) || ((value + 0xa8) == (value2 + 0xa8)))
  {
    return;
  }
  FUN_003e8f40(value + 0xa8, value2 + 0xa8);
  return;
}
