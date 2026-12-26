/* GT PSP EBOOT 0x001fae40 - leaf helper */
#include "b07_proj_04.h"
void fn_str_mcrossingevent_001fae40(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1c30, gen_str_004a493c, 0x24, gt_u32_from_ptr((const void *)gen_func_001fae08), gen_code_001faf64, gen_code_001fae2c);
    return;
  }
  return;
}
