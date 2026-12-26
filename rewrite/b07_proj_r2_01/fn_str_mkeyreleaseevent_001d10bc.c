/* GT PSP EBOOT 0x001d10bc - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mkeyreleaseevent_001d10bc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1178, gen_str_004a2cd4, 0x3c, gt_u32_from_ptr((const void *)gen_func_001d1004), gen_code_001d13b0, gen_code_001d1028);
    return;
  }
  return;
}
