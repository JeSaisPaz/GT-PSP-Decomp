/* GT PSP EBOOT 0x002173d4 - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_mvoucher_002173d4(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f2414, gen_str_004a60a8, 0x1c, gt_u32_from_ptr((const void *)gen_func_002172e8), gen_code_00217e64, gen_code_0021730c);
    return;
  }
  return;
}
