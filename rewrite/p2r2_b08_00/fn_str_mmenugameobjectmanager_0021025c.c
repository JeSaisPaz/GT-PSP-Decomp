/* GT PSP EBOOT 0x0021025c - leaf helper */
#include "p2r2_b08_00.h"
void fn_str_mmenugameobjectmanager_0021025c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f221c, gen_str_004a59f0, 0x1b0, gt_u32_from_ptr((const void *)gen_func_002101b8), gen_code_00210b08, gen_code_002101dc);
    return;
  }
  return;
}
