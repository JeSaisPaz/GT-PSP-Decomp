/* GT PSP EBOOT 0x001f99e8 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f99e8(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1ba8, gen_str_004a47c0, 0x1c, gt_u32_from_ptr((const void *)gen_func_001f9940), gen_code_001f9f74, gen_code_001f9964);
    return;
  }
  return;
}
