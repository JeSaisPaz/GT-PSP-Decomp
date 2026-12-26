/* GT PSP EBOOT 0x003d664c - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d664c(u8 *value, u32 *object2, u8 value3)
{
  Frame_003d664c frame;
  LocalView_p2r5_b15_00_003d664c_ptr *object_ptr;
  u32 *aux_ptr;
  if ((((u8 *) object2) - value) < 0x88)
  {
    FUN_003d6574((Arg0Object_16304c *) value, object2, value3);
    return;
  }
  object_ptr = (void *) (value + 0x80);
  FUN_6c6e_003d6574(value, object_ptr, value3);
  if (((void *) object2) != object_ptr)
  {
    frame.slot_20 = object_ptr->u32_0;
    while (1)
    {
      frame.slot_1c = object_ptr->u32_4;
      aux_ptr = ((void *) object_ptr) + 8;
      FUN_003d64f0(object_ptr, &frame.slot_20, aux_ptr);
      if (object2 == aux_ptr)
        break;
      frame.slot_20 = *aux_ptr;
      object_ptr = (void *) aux_ptr;
    }

  }
  return;
}
