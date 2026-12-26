/* GT PSP EBOOT 0x003d6a80 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003d6a80(Arg0Object_485b89 *object, Arg1Object_9eba0d *object2, u32 *object3, u8 value4)
{
  Frame_003d6a80 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  u32 value;
  Arg0Object_485b89 *object_ptr = 0; /* original s0 is unwritten if object2 >= object3 skips the loop; 0 matches the allowed deterministic choice. */
  LocalView_p2r9s_b15_00_003d6a80_ptr2 *item_ptr;
  s32 offset;
  void *aux_ptr;
  s32 delta;
  void *temp_ptr;
  s32 distance;
  u8 *object2_bytes = (u8 *) object2;
  u8 *object_bytes = (u8 *) object;
  distance = (object2_bytes - object_bytes) >> 3;
  frame.slot_40 = value4;
  if (0xf < (object2_bytes - object_bytes))
  {
    offset = (distance + (-2)) / 2;
    delta = 0;
    item_ptr = ((void *) object) + ((offset * 2) * 4);
    do
    {
      frame.slot_44 = item_ptr->u32_4;
      frame.slot_48 = item_ptr->u32_0;
      object_ptr = ((void *) item_ptr) + (-8);
      FUN_003d687c(object, offset - delta, distance, &frame.slot_48, item_ptr);
      word = offset != delta;
      delta = delta + 1;
      item_ptr = (void *) object_ptr;
    }
    while (word);
  }
  if (((void *) object2) < ((void *) object3))
  {
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    object_ptr = (void *) object2;
    while (1)
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      offset = FUN_aae9_00331fd8(temp_ptr, aux_ptr);
      if (offset < 0)
      {
        value = object->u32_4;
        frame.slot_4c = object_ptr->u32_4;
        GT_STORE_P(object_ptr->ptr_0 , (void *) aux_ptr);
        object_ptr->u32_4 = value;
        GT_STORE_P(frame.slot_50 , (void *) temp_ptr);
        FUN_0ca0_003d687c(object, 0, distance, &frame.slot_50, object_ptr);
      }
      object_ptr = ((void *) object_ptr) + 8;
      if (((void *) object3) <= ((void *) object_ptr))
        break;
      temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }

  }
  FUN_003d69c8(object, object2, object_ptr);
  return;
}
