/* GT PSP EBOOT 0x001707a4 - leaf helper */
#include "b05_ui_01.h"
s32 gen_b05_ui_01_001707a4(Arg0Object_b42fca *value, s32 value2)
{
  return (value->s32_a8 + (value2 * 0x30)) + 0x28;
}
