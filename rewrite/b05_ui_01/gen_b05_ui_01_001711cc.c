/* GT PSP EBOOT 0x001711cc - leaf helper */
#include "b05_ui_01.h"
void *gen_b05_ui_01_001711cc(u32 value)
{
  LocalView_b05_ui_01_001711cc_tmp *object_ptr;
  object_ptr = FUN_003e8da4();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001d3d14(value);
  }
  return object_ptr;
}
