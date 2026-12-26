/* GT PSP EBOOT 0x001f1b00 - leaf helper */
#include "b07_proj_03.h"
void fn_str_mfocusenterevent_001f1b00(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f19b4, gen_str_004a42f4, 0x24, gt_u32_from_ptr((const void *)gen_func_001f1a9c), gen_code_001f1ef4, gen_code_001f1ac0);
    return;
  }
  return;
}
