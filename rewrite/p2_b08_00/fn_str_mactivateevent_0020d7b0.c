/* GT PSP EBOOT 0x0020d7b0 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mactivateevent_0020d7b0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f21d8, gen_str_004a586c, 0x24, gt_u32_from_ptr((const void *)gen_func_0020d718), gen_code_0020ddfc, gen_code_0020d73c);
    return;
  }
  return;
}
