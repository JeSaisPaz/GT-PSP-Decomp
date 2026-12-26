/* GT PSP EBOOT 0x00172d94 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00172d94(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f0030, gen_str_0049eed0, 0x140, gen_code_00172ce4, gen_code_001731e8, gen_code_00172d08);
    return;
  }
  return;
}
