/* GT PSP EBOOT 0x00387c08 - leaf helper */
#include "p2r9s_b14_00.h"
void p2r9s_p2r9s_b14_00_00387c08(Arg0Object_ba9da9 *object, u32 *object2, u32 *object3)
{
  Frame_00387c08 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  LocalView_p2r9s_b14_00_00387c08_ptr *object_ptr;
  LocalView_p2r9s_b14_00_00387c08_ptr *item_ptr;
  u8 word;
  void *aux_ptr;
  s32 offset;
  u32 value;
  void *temp_ptr = 0; /* original s0 is unwritten if offset <= 1 skips the loop; 0 matches the allowed deterministic choice. */
  LocalView_p2r9s_b14_00_00387c08_ptr3 *node_ptr;
  s32 delta;
  s32 distance;
  u8 *object_bytes = (u8 *) object;
  offset = ((s32) ((u32) ((((u8 *) object2) - object_bytes) >> 3) * 0xaaaaaaabu));
  GT_STORE_P(frame.slot_40 , (void *) object2);
  GT_STORE_P(frame.slot_3c , (void *) object3);
  if (1 < offset)
  {
    delta = (offset + (-2)) / 2;
    node_ptr = ((void *) object) + ((delta * 6) * 4);
    distance = 0;
    do
    {
      frame.slot_6c = node_ptr->u32_4;
      frame.slot_70 = node_ptr->u32_0;
      GT_STORE_P(frame.slot_68 , 0);
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_c - node_ptr->u32_8) & 0xfffffffe));
      GT_STORE_P(frame.slot_64 , 0);
      GT_STORE_P(frame.slot_60 , 0);
      GT_STORE_P(frame.slot_68 , (void *) FUN_00257c20(aux_ptr, 4));
      temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_68)) + (u32) (__UINTPTR_TYPE__) aux_ptr));
      object_ptr = (void *) (&node_ptr->u32_8);
      item_ptr = (void *) (&node_ptr->u32_c);
      node_ptr = ((void *) node_ptr) + (-24);
      GT_STORE_P(frame.slot_64 , (void *) GT_LOAD_P(void, frame.slot_68));
      GT_STORE_P(frame.slot_60 , (void *) temp_ptr);
      GT_STORE_P(frame.slot_64 , (void *) FUN_00386654(GT_LOAD_P(void, object_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, frame.slot_68), frame.slot_8b));
      FUN_003877b4(object, delta - distance, offset, &frame.slot_70, temp_ptr);
      FUN_00386644(GT_LOAD_P(void, frame.slot_68), GT_LOAD_P(void, frame.slot_64), &frame.slot_8c);
      if (GT_LOAD_P(void, frame.slot_68) != 0)
      {
        thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_68), ((((u8 *) GT_LOAD_P(void, frame.slot_60)) - ((u8 *) GT_LOAD_P(void, frame.slot_68))) >> 1) << 1, 4);
      }
      word = delta != distance;
      distance = distance + 1;
    }
    while (word);
  }
  if (((void *) GT_LOAD_P(LocalView_p2r9s_b14_00_00387c08_ptr3, frame.slot_40)) < ((void *) GT_LOAD_P(u32, frame.slot_3c)))
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b14_00_00387c08_ptr3, frame.slot_40);
    do
    {
      delta = FUN_0038672c(GT_LOAD_P(void, node_ptr->voidptr_8), GT_LOAD_P(void, node_ptr->voidptr_c), GT_LOAD_P(u16, object->ptr_8), GT_LOAD_P(u16, object->ptr_c));
      if (delta != 0)
      {
        frame.slot_54 = node_ptr->u32_4;
        frame.slot_58 = node_ptr->u32_0;
        GT_STORE_P(frame.slot_48 , 0);
        GT_STORE_P(frame.slot_50 , 0);
        aux_ptr = (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_c - node_ptr->u32_8) & 0xfffffffe));
        GT_STORE_P(frame.slot_4c , 0);
        GT_STORE_P(frame.slot_50 , (void *) FUN_00257c20(aux_ptr, 4));
        GT_STORE_P(frame.slot_48 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_50)) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
        GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(void, frame.slot_50));
        GT_STORE_P(frame.slot_4c , (void *) FUN_ea2f_fix8f1b37_00386654(GT_LOAD_P(void, node_ptr->voidptr_8), GT_LOAD_P(void, node_ptr->voidptr_c), GT_LOAD_P(void, frame.slot_50), &frame.slot_8d));
        value = object->u32_4;
        node_ptr->u32_0 = object->u32_0;
        node_ptr->u32_4 = value;
        if (((void *) (&node_ptr->u32_8)) != (&object->ptr_8))
        {
          FUN_00386d88((LocalView_p2r9s_b14_00_00387c08_ptr3 *) (((u8 *) node_ptr) + 8), (Arg0Object_ba9da9 *) (object_bytes + 8));
        }
        aux_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, frame.slot_4c)) - ((u8 *) GT_LOAD_P(void, frame.slot_50))) & 0xfffffffe));
        frame.slot_84 = frame.slot_54;
        frame.slot_88 = frame.slot_58;
        GT_STORE_P(frame.slot_80 , 0);
        GT_STORE_P(frame.slot_7c , 0);
        GT_STORE_P(frame.slot_78 , 0);
        GT_STORE_P(frame.slot_80 , (void *) FUN_00257c20(aux_ptr, 4));
        temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_80)) + (u32) (__UINTPTR_TYPE__) aux_ptr));
        GT_STORE_P(frame.slot_7c , (void *) GT_LOAD_P(void, frame.slot_80));
        GT_STORE_P(frame.slot_78 , (void *) temp_ptr);
        GT_STORE_P(frame.slot_7c , (void *) FUN_00386654(GT_LOAD_P(void, frame.slot_50), GT_LOAD_P(void, frame.slot_4c), GT_LOAD_P(void, frame.slot_80), &frame.slot_8e));
        FUN_003877b4(object, 0, offset, &frame.slot_88, temp_ptr);
        FUN_00386644(GT_LOAD_P(void, frame.slot_80), GT_LOAD_P(void, frame.slot_7c), &frame.slot_8f);
        if (GT_LOAD_P(void, frame.slot_80) != 0)
        {
          thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_80), ((((u8 *) GT_LOAD_P(void, frame.slot_78)) - ((u8 *) GT_LOAD_P(void, frame.slot_80))) >> 1) << 1, 4);
        }
        FUN_00386644(GT_LOAD_P(void, frame.slot_50), GT_LOAD_P(void, frame.slot_4c), &frame.slot_90);
        if (GT_LOAD_P(void, frame.slot_50) != 0)
        {
          thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_50), ((((u8 *) GT_LOAD_P(void, frame.slot_48)) - ((u8 *) GT_LOAD_P(void, frame.slot_50))) >> 1) << 1, 4);
        }
      }
      node_ptr = (LocalView_p2r9s_b14_00_00387c08_ptr3 *) (((u8 *) node_ptr) + 24);
    }
    while (((void *) node_ptr) < ((void *) GT_LOAD_P(u32, frame.slot_3c)));
  }
  FUN_003879e8(object, GT_LOAD_P(LocalView_p2r9s_b14_00_00387c08_ptr3, frame.slot_40), temp_ptr);
  return;
}
