/* GT PSP EBOOT 0x001f14ac - leaf helper */
#include "b07_proj_03.h"
void fn_str_mfocusleaveevent_001f14ac(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1998, gen_str_004a4278, 0x24, gt_u32_from_ptr((const void *)gen_func_001f1448), gen_code_001f18a0, gen_code_001f146c);
    return;
  }
  return;
}
