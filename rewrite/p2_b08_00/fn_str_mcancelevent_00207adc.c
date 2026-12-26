/* GT PSP EBOOT 0x00207adc - leaf helper */
#include "p2_b08_00.h"
void fn_str_mcancelevent_00207adc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f1fc4, gen_str_004a5280, 0x24, gt_u32_from_ptr((const void *)gen_func_002079c4), gen_code_00208054, gen_code_002079e8);
    return;
  }
  return;
}
