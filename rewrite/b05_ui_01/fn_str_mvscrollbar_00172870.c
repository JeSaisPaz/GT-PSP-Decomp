/* GT PSP EBOOT 0x00172870 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mvscrollbar_00172870(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f0014, gen_str_0049ee60, 0x150, gen_code_001727c0, gen_code_00172cc4, gen_code_001727e4);
    return;
  }
  return;
}
