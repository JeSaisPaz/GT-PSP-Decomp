/* GT PSP EBOOT 0x00208990 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mbuttonevent_00208990(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f2018, gen_str_004a53f4, 0x34, gt_u32_from_ptr((const void *)gen_func_00208924), gen_code_00208f74, gen_code_00208948);
    return;
  }
  return;
}
