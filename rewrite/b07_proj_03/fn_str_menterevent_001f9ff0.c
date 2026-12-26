/* GT PSP EBOOT 0x001f9ff0 - leaf helper */
#include "b07_proj_03.h"
void fn_str_menterevent_001f9ff0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f1bc4, gen_str_004a4850, 0x24, gt_u32_from_ptr((const void *)gen_func_001f9f8c), gen_code_001fa114, gen_code_001f9fb0);
    return;
  }
  return;
}
