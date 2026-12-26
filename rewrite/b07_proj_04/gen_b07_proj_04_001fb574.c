/* GT PSP EBOOT 0x001fb574 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fb574(Arg0Object_53be46 *value, Arg1Object_f8840e *value2)
{
  Frame_001fb574 frame;
  LocalView_b07_proj_04_001fb574_tmp *object_ptr;
  u32 result;
  FUN_0020b560(value, value2);
  if (value2 != 0)
  {
    FUN_1eba_001b4ba0(((void *) value) + 0x78);
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fb574_tmp, value2->ptr_84);
    result = value->u32_84;
    if (object_ptr != 0)
    {
      do
      {
        FUN_00273444(frame.slot_30, object_ptr);
        FUN_6c6e_0020bd80(frame.slot_2c, frame.slot_30);
        FUN_002579ec(frame.slot_30);
        FUN_001b4c6c(((void *) value) + 0x78, frame.slot_2c[0], result);
        FUN_002579ec(frame.slot_2c);
        object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fb574_tmp, object_ptr->ptr_54);
      }
      while (object_ptr != 0);
    }
    result = value2->u32_94;
    value->u8_98 = value2->u8_98;
    value->u32_94 = result;
  }
  return;
}
