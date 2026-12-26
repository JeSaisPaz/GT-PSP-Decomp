/* GT PSP EBOOT 0x0038ed1c - leaf helper */
#include "p2r4_b14_00.h"
void gen_p2r4_b14_00_0038ed1c(void *value, u32 *object2)
{
  u8 *value_bytes = (u8 *) value;
  Frame_0038ed1c frame;
  LocalView_p2r4_b14_00_0038ed1c_ptr *object_ptr;
  if (((((u8 *) object2) - value_bytes) >> 3) < 0x11)
  {
    FUN_0038ec28(value, object2);
    return;
  }
  object_ptr = (void *) (value_bytes + 0x80);
  FUN_0038ec28(value, object_ptr);
  for (; ((void *) object2) != object_ptr; object_ptr = ((void *) object_ptr) + 8)
  {
    frame.slot_1c = object_ptr->u32_4;
    frame.slot_20 = object_ptr->u32_0;
    FUN_6c6e_0038ea3c(object_ptr, &frame.slot_20);
  }

  return;
}
