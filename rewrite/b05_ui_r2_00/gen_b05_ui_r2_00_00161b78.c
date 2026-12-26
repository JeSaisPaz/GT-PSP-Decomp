/* GT PSP EBOOT 0x00161b78 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00161b78(s32 value)
{
  if (value == 0)
  {
    return;
  }
  thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)value), 0x34, 4);
  return;
}
