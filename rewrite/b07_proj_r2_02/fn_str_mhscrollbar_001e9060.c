/* GT PSP EBOOT 0x001e9060 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_mhscrollbar_001e9060(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f1788, gen_str_004a3cf8, 0x150, gen_code_001e8fb0, gen_code_001e94b4, gen_code_001e8fd4);
    return;
  }
  return;
}
