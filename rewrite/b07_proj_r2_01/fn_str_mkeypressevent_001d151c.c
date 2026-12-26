/* GT PSP EBOOT 0x001d151c - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mkeypressevent_001d151c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1194, gen_str_004a2d50, 0x40, gt_u32_from_ptr((const void *)gen_func_001d1464), gen_code_001d1a84, gen_code_001d1488);
    return;
  }
  return;
}
