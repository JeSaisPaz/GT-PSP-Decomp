/* GT PSP EBOOT 0x001d1c34 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mkeyevent_001d1c34(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f11b0, gen_str_004a2dd4, 0x3c, gt_u32_from_ptr((const void *)gen_func_001d1b3c), gen_code_001d2608, gen_code_001d1b60);
    return;
  }
  return;
}
