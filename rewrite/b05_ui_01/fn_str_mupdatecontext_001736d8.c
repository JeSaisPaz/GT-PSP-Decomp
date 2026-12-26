/* GT PSP EBOOT 0x001736d8 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mupdatecontext_001736d8(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f004c, gen_str_0049ef48, 0x210, gt_u32_from_ptr((const void *)gen_func_00173228), gen_code_00176238, gen_code_0017324c);
    FUN_0031c95c(gen_arru32_004f0068, gen_arru8_00487dac, 2);
    return;
  }
  return;
}
