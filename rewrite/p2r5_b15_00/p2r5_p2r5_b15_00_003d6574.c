/* GT PSP EBOOT 0x003d6574 - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d6574(Arg0Object_16304c *object, u32 *object2, u8 value3)
{
  Frame_003d6574 frame;
  Arg0Object_16304c *object_ptr;
  s32 state;
  u32 word;
  u32 *cursor;
  s32 offset;
  u32 *scan_ptr;
  void *aux_ptr;
  u32 value;
  frame.slot_30 = value3;
  object_ptr = object;
  if (((void *) object) != object2)
  {
    while (object_ptr = ((void *) object_ptr) + 8, ((void *) object2) != object_ptr)
    {
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
      value = object_ptr->u32_4;
      state = FUN_aae9_00331fd8(aux_ptr, GT_LOAD_P(u8, object->ptr_0));
      if (state < 0)
      {
        state = (((u8 *) object_ptr) - ((u8 *) object)) >> 3;
        if (0 < state)
        {
          offset = 0;
          cursor = ((void *) object_ptr) + 8;
          scan_ptr = (void *) object_ptr;
          do
          {
            word = scan_ptr[-1];
            offset = offset + 1;
            cursor[-2] = scan_ptr[-2];
            cursor[-1] = word;
            cursor = (u32 *) (((u8 *) cursor) + (-8));
            scan_ptr = (u32 *) (((u8 *) scan_ptr) + (-8));
          }
          while (state != offset);
        }
        object->u32_4 = value;
        GT_STORE_P(object->ptr_0 , aux_ptr);
      }
      else
      {
        GT_STORE_P(frame.slot_40 , aux_ptr);
        frame.slot_3c = value;
        FUN_003d64f0(object_ptr, &frame.slot_40, object_ptr);
      }
    }

  }
  return;
}
