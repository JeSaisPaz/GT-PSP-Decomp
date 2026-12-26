/* GT PSP EBOOT 0x00162174 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00162174(void *value)
{
  s32 state;
  s32 status;
  state = FUN_00162168(value);
  if ((state == 0) && ((status = FUN_00161ce8(value, 0, 0), status == 0)))
  {
    return 0;
  }
  return 1;
}
