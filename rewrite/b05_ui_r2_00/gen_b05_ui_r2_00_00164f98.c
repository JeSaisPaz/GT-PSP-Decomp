/* GT PSP EBOOT 0x00164f98 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00164f98(s32 value)
{
  if (value == 0)
  {
    return;
  }
  FUN_5ca4_002579ec(value + 0x24);
  thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)value), 0x2c, 4);
  return;
}
