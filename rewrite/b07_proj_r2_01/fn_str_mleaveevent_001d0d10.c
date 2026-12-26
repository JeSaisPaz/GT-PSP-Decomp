/* GT PSP EBOOT 0x001d0d10 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mleaveevent_001d0d10(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f115c, gen_str_004a2c64, 0x24, gt_u32_from_ptr((const void *)gen_func_001d0cac), gen_code_001d0e34, gen_code_001d0cd0);
    return;
  }
  return;
}
