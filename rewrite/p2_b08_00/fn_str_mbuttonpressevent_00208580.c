/* GT PSP EBOOT 0x00208580 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mbuttonpressevent_00208580(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f1ffc, gen_str_004a5378, 0x34, gt_u32_from_ptr((const void *)gen_func_002084c8), gen_code_00208874, gen_code_002084ec);
    return;
  }
  return;
}
