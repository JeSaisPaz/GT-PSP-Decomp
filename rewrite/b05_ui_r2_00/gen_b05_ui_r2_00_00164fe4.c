/* GT PSP EBOOT 0x00164fe4 - leaf helper */
#include "b05_ui_r2_00.h"
LocalView_b05_ui_r2_00_00164fe4_ptr *gen_b05_ui_r2_00_00164fe4(void)
{
  LocalView_b05_ui_r2_00_00164fe4_ptr *object_ptr;
  object_ptr = FUN_00257c20(0x2c, 4);
  if (object_ptr != 0)
  {
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0x3f800000;
    object_ptr->u32_14 = 0;
    object_ptr->u32_18 = 0x3f800000;
    object_ptr->u32_c = 0x3f800000;
    object_ptr->u32_0 = 0;
    object_ptr->u32_1c = 0x3f800000;
    object_ptr->u32_10 = 0;
    object_ptr->u32_20 = 0;
    thunk_FUN_d970_00257ab8(((void *) object_ptr) + 0x24, gen_arrs32_004f2ed8);
    object_ptr->u32_28 = object_ptr->u32_28 & 0xfffffffc;
  }
  return object_ptr;
}
