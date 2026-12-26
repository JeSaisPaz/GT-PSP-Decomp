/* GT PSP EBOOT 0x0032dd40 - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_0032dd40(Arg0Object_a12b1c *object, Arg1Object_0db3f7 *value2, Arg2Object_b293d0 *object3, u32 value4, u32 *object5)
{
  Frame_0032dd40 frame;
  s32 state;
  u32 word;
  u32 value;
  u32 data_word;
  Arg2Object_b293d0 *object_ptr;
  Arg2Object_b293d0 *item_ptr;
  (void) value4;
  object_ptr = (void *) frame.slot_90;
  item_ptr = (void *) frame.slot_90;
  state = GT_LOAD_FN(Vcall_0032dd40_1, GT_LOAD_P(Vtable_0032dd40_object, object->ptr_0)->ptr_64)(object);
  if ((state != 0) && ((state = sceNetApctlGetInfo_00476f20(0xd, frame.slot_90), (-1) < state)))
  {
    value2->u8_0 = GT_LOAD_P(Arg2Object_b293d0, frame.slot_90[0]) == ((void *) ((__INTPTR_TYPE__) 1));
    if (GT_LOAD_P(Arg2Object_b293d0, frame.slot_90[0]) != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      return 1;
    }
    state = sceNetApctlGetInfo_00476f20(0xe, frame.slot_90);
    if ((-1) < state)
    {
      if ((((u32) ((__UINTPTR_TYPE__) object3)) & 3) == 0)
      {
        do
        {
          value = item_ptr->u32_4;
          word = item_ptr->u32_8;
          data_word = item_ptr->u32_c;
          object3->u32_0 = item_ptr->u32_0;
          item_ptr = ((void *) item_ptr) + 0x10;
          object3->u32_4 = value;
          object3->u32_8 = word;
          object3->u32_c = data_word;
          object3 = ((void *) object3) + 0x10;
        }
        while (((void *) item_ptr) != ((u32 *) (((u8 *) frame.slot_90) + 128)));
      }
      else
      {
        do
        {
          word = object_ptr->u32_4;
          object3->u32_0 = object_ptr->u32_0;
          value = object_ptr->u32_8;
          object3->u32_4 = word;
          word = object_ptr->u32_c;
          object_ptr = ((void *) object_ptr) + 0x10;
          object3->u32_8 = value;
          object3->u32_c = word;
          object3 = ((void *) object3) + 0x10;
        }
        while (((void *) object_ptr) != ((u32 *) (((u8 *) frame.slot_90) + 128)));
      }
      state = sceNetApctlGetInfo_00476f20(0xf, frame.slot_90);
      if ((-1) < state)
      {
        *object5 = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(Arg2Object_b293d0, frame.slot_90[0]))) & 0xffff;
        return 1;
      }
    }
  }
  return 0;
}
