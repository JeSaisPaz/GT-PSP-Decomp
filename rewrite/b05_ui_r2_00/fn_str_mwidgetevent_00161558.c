/* GT PSP EBOOT 0x00161558 - leaf helper */
#include "b05_ui_r2_00.h"
void fn_str_mwidgetevent_00161558(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004efa38, gen_str_0049e43c, 0x24, gt_u32_from_ptr((const void *)gen_func_00161424), gen_code_00161698, gen_code_00161448);
    return;
  }
  return;
}
