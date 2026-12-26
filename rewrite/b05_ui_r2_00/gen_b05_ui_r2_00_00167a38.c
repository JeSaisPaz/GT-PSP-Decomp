/* GT PSP EBOOT 0x00167a38 - leaf helper */
#include "b05_ui_r2_00.h"
void *gen_b05_ui_r2_00_00167a38(u32 value)
{
  LocalView_b05_ui_r2_00_00167a38_tmp *object_ptr;
  object_ptr = FUN_003e5c08();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001b8c58(value);
  }
  return object_ptr;
}
