/* GT PSP EBOOT 0x001ecc34 - leaf helper */
#include "b07_proj_03.h"
void fn_str_mfunctionevent_001ecc34(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f18ac, gen_str_004a3ff0, 0x2c, gt_u32_from_ptr((const void *)gen_func_001ecbfc), gen_code_001ed054, gen_code_001ecc20);
    return;
  }
  return;
}
