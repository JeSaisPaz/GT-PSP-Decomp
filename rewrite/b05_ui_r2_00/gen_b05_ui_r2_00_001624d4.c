/* GT PSP EBOOT 0x001624d4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001624d4(u32 value, u32 value2)
{
  switch (value2)
  {
    case 0:
      FUN_00162480(value, 0);
      return;

    case 1:
      FUN_00162480(value, 1);
      FUN_001621b8(0.5f, value);
      return;

    case 2:
      FUN_00162480(value, 1);
      FUN_001621b8(0.0f, value);
      return;

    case 3:
      FUN_00162480(value, 1);
      FUN_001621b8(1.0f, value);
      return;

    case 4:
      FUN_001622f8(value, 1);
      return;

    default:
      return;

  }

}
