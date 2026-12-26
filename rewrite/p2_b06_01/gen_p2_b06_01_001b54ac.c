/* GT PSP EBOOT 0x001b54ac - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b54ac(s32 value, Arg1Object_7ca0d3 *value2)
{
  Frame_001b54ac frame;
  LocalView_p2_b06_01_001b54ac_tmp *object_ptr;
  FUN_001b91e0(value, value2);
  if (value2 != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b54ac_tmp, value2->ptr_70);
    if (object_ptr != 0)
    {
      do
      {
        FUN_6c6e_00273444(frame.slot_30, object_ptr);
        FUN_001b73a8(frame.slot_2c, frame.slot_30);
        FUN_002579ec(frame.slot_30);
        FUN_001b4f30(value + 100, frame.slot_2c[0]);
        FUN_002579ec(frame.slot_2c);
        object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b54ac_tmp, object_ptr->ptr_54);
      }
      while (object_ptr != 0);
    }
  }
  return;
}
