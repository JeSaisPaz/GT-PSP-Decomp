/* GT PSP EBOOT 0x003870bc - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003870bc(Arg0Object_ba9da9 *object, u32 *object2)
{
  Frame_003870bc frame;
  void *aux_ptr;
  void *temp_ptr;
  u32 *call_ptr;
  u32 word;
  u32 *data_ptr;
  LocalView_p2r9g_b14_00_003870bc_ptr4 *object_ptr;
  LocalView_p2r9g_b14_00_003870bc_ptr4 *item_ptr;
  void *cursor;
  LocalView_p2r9g_b14_00_003870bc_ptr5 *node_ptr;
  void *work_ptr;
  void *state_ptr;
  u8 *object_bytes = (u8 *) object;
  if ((((void *) object) != object2) && ((node_ptr = ((void *) object) + 0x18, ((void *) node_ptr) != object2)))
  {
    GT_STORE_P(frame.slot_40 , (void *) object2);
    do
    {
      frame.slot_60 = node_ptr->u32_0;
      frame.slot_5c = node_ptr->u32_4;
      GT_STORE_P(frame.slot_54 , 0);
      work_ptr = (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_c - node_ptr->u32_8) & 0xfffffffe));
      GT_STORE_P(frame.slot_58 , 0);
      GT_STORE_P(frame.slot_50 , 0);
      GT_STORE_P(frame.slot_58 , (void *) FUN_23e6_00257c20(work_ptr, 4));
      GT_STORE_P(frame.slot_50 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_58)) + (u32) (__UINTPTR_TYPE__) work_ptr))));
      GT_STORE_P(frame.slot_54 , (void *) GT_LOAD_P(void, frame.slot_58));
      GT_STORE_P(frame.slot_54 , (void *) FUN_ea2f_fix8f1b37_00386654(GT_LOAD_P(void, node_ptr->voidptr_8), GT_LOAD_P(void, node_ptr->voidptr_c), GT_LOAD_P(void, frame.slot_58), frame.slot_7d));
      state_ptr = (void *) FUN_0038672c(GT_LOAD_P(void, frame.slot_58), GT_LOAD_P(void, frame.slot_54), GT_LOAD_P(u16, object->ptr_8), GT_LOAD_P(u16, object->ptr_c));
      if (state_ptr == 0)
      {
        work_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, frame.slot_54)) - ((u8 *) GT_LOAD_P(void, frame.slot_58))) & 0xfffffffe));
        frame.slot_74 = frame.slot_5c;
        frame.slot_78 = frame.slot_60;
        GT_STORE_P(frame.slot_70 , 0);
        GT_STORE_P(frame.slot_6c , 0);
        GT_STORE_P(frame.slot_68 , 0);
        GT_STORE_P(frame.slot_70 , (void *) FUN_23e6_00257c20(work_ptr, 4));
        temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_70)) + (u32) (__UINTPTR_TYPE__) work_ptr));
        GT_STORE_P(frame.slot_6c , (void *) GT_LOAD_P(void, frame.slot_70));
        GT_STORE_P(frame.slot_68 , (void *) temp_ptr);
        GT_STORE_P(frame.slot_6c , (void *) FUN_2613_00386654(GT_LOAD_P(void, frame.slot_58), GT_LOAD_P(void, frame.slot_54), GT_LOAD_P(void, frame.slot_70), &frame.slot_7e));
        FUN_00386fe8(node_ptr, &frame.slot_78, temp_ptr);
        FUN_00386644(GT_LOAD_P(void, frame.slot_70), GT_LOAD_P(void, frame.slot_6c), &frame.slot_7f);
        if (GT_LOAD_P(void, frame.slot_70) != 0)
        {
          thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_70), ((((u8 *) GT_LOAD_P(void, frame.slot_68)) - ((u8 *) GT_LOAD_P(void, frame.slot_70))) >> 1) << 1, 4);
        }
      }
      else
      {
        state_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) ((((u8 *) node_ptr) - object_bytes) >> 3) * 0xaaaaaaabu))));
        if (state_ptr != 0)
        {
          call_ptr = ((void *) node_ptr) + (-24);
          cursor = 0;
          data_ptr = ((void *) node_ptr) + 0x18;
          object_ptr = (void *) node_ptr;
          item_ptr = (void *) call_ptr;
          do
          {
            word = item_ptr->u32_4;
            object_ptr->u32_0 = item_ptr->u32_0;
            cursor = cursor + 1;
            item_ptr = ((void *) item_ptr) + (-24);
            object_ptr->u32_4 = word;
            object_ptr = ((void *) object_ptr) + (-24);
            if (((u32 *) (((u8 *) data_ptr) + (-16))) != ((u32 *) (((u8 *) call_ptr) + 8)))
            {
              FUN_00386d88((u32 *) (((u8 *) data_ptr) + (-16)), (u32 *) (((u8 *) call_ptr) + 8));
            }
            call_ptr = (u32 *) (((u8 *) call_ptr) + (-24));
            data_ptr = (u32 *) (((u8 *) data_ptr) + (-24));
          }
          while (state_ptr != cursor);
        }
        object->u32_0 = frame.slot_60;
        object->u32_4 = frame.slot_5c;
        if (((void *) (&object->ptr_8)) != (&frame.slot_58))
        {
          FUN_00386d88((Arg0Object_ba9da9 *) (object_bytes + 8), &frame.slot_58);
        }
      }
      node_ptr = (LocalView_p2r9g_b14_00_003870bc_ptr5 *) (((u8 *) node_ptr) + 24);
      FUN_00386644(GT_LOAD_P(void, frame.slot_58), GT_LOAD_P(void, frame.slot_54), &frame.slot_80);
      if (GT_LOAD_P(void, frame.slot_58) != 0)
      {
        thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_58), ((((u8 *) GT_LOAD_P(void, frame.slot_50)) - ((u8 *) GT_LOAD_P(void, frame.slot_58))) >> 1) << 1, 4);
      }
    }
    while (((void *) node_ptr) != GT_LOAD_P(u32, frame.slot_40));
  }
  return;
}
