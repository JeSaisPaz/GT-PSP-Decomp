/* GT PSP EBOOT 0x00162610 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162610(u32 value, u32 value2)
{
  switch (value2)
  {
    case 0:
      FUN_001625bc(value, 0);
      return;

    case 1:
      FUN_001625bc(value, 1);
      FUN_00162204(0.5f, value);
      return;

    case 2:
      FUN_001625bc(value, 1);
      FUN_00162204(0.0f, value);
      return;

    case 3:
      FUN_001625bc(value, 1);
      FUN_00162204(1.0f, value);
      return;

    case 4:
      FUN_001623bc(gt_ptr_from_u32(value), 1);
      return;

    default:
      return;

  }

}
