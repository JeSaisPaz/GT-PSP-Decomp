/* GT PSP EBOOT 0x003874a4 - leaf helper */
#include "p2r8_b14_00.h"
Arg0Object_59136f *p2r8_p2r8_b14_00_003874a4(Arg0Object_59136f *object, u32 *object2, Arg2Object_db51fe *value3)
{
  Frame_003874a4 frame;
  u32 offset;
  s32 state;
  u32 word;
  u32 *cursor;
  s32 *aux_ptr;
  while (1)
  {
    while (1)
    {
      state = FUN_b680_0038672c(GT_LOAD_P(void, object->voidptr_8), GT_LOAD_P(void, object->voidptr_c), GT_LOAD_P(u16, value3->ptr_8), GT_LOAD_P(u16, value3->ptr_c));
      if (state == 0)
        break;
      object = ((void *) object) + 0x18;
    }

    do
    {
      cursor = object2;
      object2 = (u32 *) (((u8 *) cursor) + (-24));
      aux_ptr = (void *) (((u8 *) cursor) + (-16));
      state = FUN_d4b1_0038672c(GT_LOAD_P(u16, value3->ptr_8), GT_LOAD_P(u16, value3->ptr_c), cursor[-4], cursor[-3]);
    }
    while (state != 0);
    if (((void *) object2) <= ((void *) object))
      break;
    frame.slot_38 = object->u32_0;
    frame.slot_34 = object->u32_4;
    GT_STORE_P(frame.slot_28 , 0);
    offset = (object->u32_c - object->u32_8) & 0xfffffffe;
    GT_STORE_P(frame.slot_2c , 0);
    GT_STORE_P(frame.slot_30 , 0);
    GT_STORE_P(frame.slot_30 , FUN_2dd3_00257c20(offset, 4));
    GT_STORE_P(frame.slot_28 , GT_LOAD_P(void, frame.slot_30) + offset);
    GT_STORE_P(frame.slot_2c , GT_LOAD_P(void, frame.slot_30));
    GT_STORE_P(frame.slot_2c , FUN_ea2f_fix8f1b37_00386654(GT_LOAD_P(void, object->voidptr_8), GT_LOAD_P(void, object->voidptr_c), GT_LOAD_P(void, frame.slot_30), frame.slot_3f));
    word = cursor[-5];
    object->u32_0 = *object2;
    object->u32_4 = word;
    if (((void *) (&object->u32_8)) != aux_ptr)
    {
      FUN_422e_00386d88(&object->u32_8, aux_ptr);
    }
    *object2 = frame.slot_38;
    cursor[-5] = frame.slot_34;
    if (((void *) aux_ptr) != (&frame.slot_30))
    {
      FUN_1eba_00386d88(aux_ptr, &frame.slot_30);
    }
    FUN_00386644(GT_LOAD_P(void, frame.slot_30), GT_LOAD_P(void, frame.slot_2c), &frame.slot_40);
    if (GT_LOAD_P(void, frame.slot_30) == 0)
    {
      object = ((void *) object) + 0x18;
    }
    else
    {
      thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_30), ((((u8 *) GT_LOAD_P(void, frame.slot_28)) - ((u8 *) GT_LOAD_P(void, frame.slot_30))) >> 1) << 1, 4);
      object = ((void *) object) + 0x18;
    }
  }

  return object;
}
