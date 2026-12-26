/* GT PSP EBOOT 0x003877b4 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003877b4(void *value, void *value2, void *value3, u32 *object4)
{
  Frame_003877b4 frame;
  u32 offset;
  s32 state;
  void *cursor;
  u32 word;
  LocalView_p2r9g_b14_00_003877b4_ptr *object_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b14_00_003877b4_ptr *item_ptr;
  cursor = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) value2)) * 2) + 2));
  frame.slot_40 = (s32) ((__INTPTR_TYPE__) value2);
  GT_STORE_P(frame.slot_3c , (void *) object4);
  if (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) value3))
  {
    aux_ptr = value2;
    do
    {
      value2 = cursor + (-1);
      item_ptr = (((s32) ((__INTPTR_TYPE__) value2)) * 0x18) + value;
      object_ptr = (((s32) ((__INTPTR_TYPE__) cursor)) * 0x18) + value;
      state = FUN_8433_0038672c(GT_LOAD_P(u16, object_ptr->ptr_8), GT_LOAD_P(u16, object_ptr->ptr_c), GT_LOAD_P(u16, item_ptr->ptr_8), GT_LOAD_P(u16, item_ptr->ptr_c));
      if (state == 0)
      {
        item_ptr = object_ptr;
        value2 = cursor;
      }
      word = item_ptr->u32_4;
      object_ptr = (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x18) + value;
      object_ptr->u32_0 = item_ptr->u32_0;
      object_ptr->u32_4 = word;
      if ((&object_ptr->ptr_8) != (&item_ptr->ptr_8))
      {
        FUN_00386d88(&object_ptr->ptr_8, &item_ptr->ptr_8);
      }
      cursor = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) value2)) * 2) + 2));
      aux_ptr = value2;
    }
    while (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) value3));
  }
  aux_ptr = value2;
  if (value3 == cursor)
  {
    aux_ptr = cursor + (-1);
    object_ptr = (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x18) + value;
    word = object_ptr->u32_4;
    item_ptr = (((s32) ((__INTPTR_TYPE__) value2)) * 0x18) + value;
    item_ptr->u32_0 = object_ptr->u32_0;
    item_ptr->u32_4 = word;
    if ((&item_ptr->ptr_8) != (&object_ptr->ptr_8))
    {
      FUN_1eba_00386d88((LocalView_p2r9g_b14_00_003877b4_ptr *) (((u8 *) item_ptr) + 8), ((u8 *) object_ptr) + 8);
    }
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003877b4_ptr, frame.slot_3c);
  GT_STORE_P(frame.slot_48 , 0);
  GT_STORE_P(frame.slot_54 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003877b4_ptr, frame.slot_3c))[1]));
  frame.slot_58 = GT_LOAD_P(LocalView_p2r9g_b14_00_003877b4_ptr, frame.slot_3c)->u32_0;
  offset = (((u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003877b4_ptr, frame.slot_3c))[3])) - ((u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003877b4_ptr, frame.slot_3c))[2]))) & 0xfffffffe;
  GT_STORE_P(frame.slot_50 , 0);
  GT_STORE_P(frame.slot_4c , 0);
  GT_STORE_P(frame.slot_50 , (void *) FUN_2dd3_00257c20(offset, 4));
  cursor = GT_LOAD_P(void, frame.slot_50) + offset;
  GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(void, frame.slot_50));
  GT_STORE_P(frame.slot_48 , (void *) cursor);
  GT_STORE_P(frame.slot_4c , (LocalView_p2r9g_b14_00_003877b4_ptr *) FUN_b6f7_fixfdd828_00386654(GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003877b4_ptr, frame.slot_3c))[2]), GT_LOAD_P(u16, item_ptr->ptr_c), GT_LOAD_P(void, frame.slot_50), frame.slot_5f));
  FUN_00387630(value, aux_ptr, frame.slot_40, &frame.slot_58, cursor);
  FUN_00386644(GT_LOAD_P(void, frame.slot_50), GT_LOAD_P(LocalView_p2r9g_b14_00_003877b4_ptr, frame.slot_4c), &frame.slot_60);
  if (GT_LOAD_P(void, frame.slot_50) != 0)
  {
    thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_50), ((((u8 *) GT_LOAD_P(void, frame.slot_48)) - ((u8 *) GT_LOAD_P(void, frame.slot_50))) >> 1) << 1, 4);
  }
  return;
}
