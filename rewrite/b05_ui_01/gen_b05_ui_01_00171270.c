/* GT PSP EBOOT 0x00171270 - leaf helper */
#include "b05_ui_01.h"
void *gen_b05_ui_01_00171270(u32 value)
{
  LocalView_b05_ui_01_00171270_tmp *object_ptr;
  object_ptr = FUN_003e8e24();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001d4eb8(value);
  }
  return object_ptr;
}
