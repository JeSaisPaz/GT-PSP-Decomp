/* GT PSP EBOOT 0x00170978 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00170978(Arg0Object_b42fca *value, s32 value2)
{
  if (value2 < 0)
  {
    return;
  }
  FUN_003e8a44(&value->s32_a8, value->s32_a8 + (value2 * 0x30));
  return;
}
