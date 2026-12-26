/* GT PSP EBOOT 0x0016490c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_0016490c(Arg0Object_849e96 *value)
{
  s32 state;
  s32 status;
  LocalView_b05_ui_r2_00_0016490c_ptr *object_ptr;
  state = FUN_00162174(value);
  status = value->s32_80;
  if (state == 0)
  {
    if (status != 0)
    {
      value->u32_80 = 0;
      FUN_00161b78(status);
      return;
    }
  }
  else
    if (status == 0)
  {
    object_ptr = FUN_00257c20(0x34, 4);
    if (object_ptr != 0)
    {
      object_ptr->u32_24 = 0x3f000000;
      object_ptr->u32_30 = (object_ptr->u32_30 & 0xffffe00f) | 0xf;
      object_ptr->u32_0 = 0;
      object_ptr->u32_4 = 0;
      object_ptr->u32_8 = 0;
      object_ptr->u32_c = 0;
      object_ptr->u32_10 = 0;
      object_ptr->u32_14 = 0;
      object_ptr->u32_18 = 0;
      object_ptr->u32_1c = 0;
      object_ptr->u32_20 = 0x3f000000;
      object_ptr->u16_28 = 0;
      object_ptr->u16_2a = 0;
      object_ptr->u16_2c = 0;
      object_ptr->u16_2e = 0;
    }
    GT_STORE_P(value->ptr_80 , (void *) object_ptr);
  }
  return;
}
