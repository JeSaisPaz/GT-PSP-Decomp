/* GT PSP EBOOT 0x001b5f24 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mnodeevent_001b5f24(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f0ca4, gen_str_004a1bac, 0x20, gt_u32_from_ptr((const void *)gen_func_001b5e6c), gen_code_001b60a0, gen_code_001b5e90);
    return;
  }
  return;
}
