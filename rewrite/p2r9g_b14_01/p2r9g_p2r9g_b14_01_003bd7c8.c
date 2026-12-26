/* GT PSP EBOOT 0x003bd7c8 - leaf helper */
#include "p2r9g_b14_01.h"
Arg0Object_fab6ef *p2r9g_p2r9g_b14_01_003bd7c8(Arg0Object_fab6ef *object, Arg1Object_682b06 *object2, Arg2Object_9eba0d *object3)
{
  Frame_003bd7c8 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  LocalView_p2r9g_b14_01_003bd7c8_ptr *object_ptr;
  s32 state;
  u32 word;
  u32 *aux_ptr;
  LocalView_p2r9g_b14_01_003bd7c8_ptr3 *item_ptr;
  u32 status;
  s32 *temp_ptr;
  LocalView_p2r9g_b14_01_003bd7c8_ptr5 *node_ptr;
  u32 mode;
  LocalView_p2r9g_b14_01_003bd7c8_ptr6 *record_ptr;
  u32 *call_ptr;
  void *data_ptr;
  LocalView_p2r9g_b14_01_003bd7c8_tmp6 *owner_ptr;
  u64 result;
  if (object2->s32_0 == 0)
  {
    object->u8_0 = 1;
    object->u32_4 = 0;
    object->u32_8 = 0;
  }
  else
  {
    FUN_00330888(object2->s32_0 + 0x6c);
    owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_tmp6, owner_ptr->ptr_98);
    call_ptr = (void *) (&owner_ptr->ptr_98);
    node_ptr = (void *) call_ptr;
    if (((void *) object_ptr) != call_ptr)
    {
      data_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
      do
      {
        mode = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_8) + (-0xc)));
        frame.slot_7c = mode;
        status = *((u32 *) (((u8 *) data_ptr) + (-0xc)));
        frame.slot_78 = status;
        aux_ptr = &frame.slot_78;
        if (mode <= status)
        {
          aux_ptr = &frame.slot_7c;
        }
        state = FUN_a961_00332170(GT_LOAD_P(u8, object_ptr->ptr_8), data_ptr, *aux_ptr);
        if (state == 0)
        {
          node_ptr = (void *) object_ptr;
          if (mode == status)
            break;
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_ptr, object_ptr->ptr_0);
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_ptr, object_ptr->ptr_0);
        }
        node_ptr = (void *) object_ptr;
      }
      while (((void *) call_ptr) != object_ptr);
    }
    if (((void *) (&owner_ptr->ptr_98)) == node_ptr)
    {
      GT_STORE_P(frame.slot_64 , (void *) gen_arru8_005712a4);
      frame.slot_60 = 0;
      GT_STORE_P(frame.slot_5c , 0);
      frame.slot_58 = 0;
      GT_STORE_P(frame.slot_54 , 0);
      frame.slot_50 = 0;
      frame.slot_4c = 0;
      owner_ptr = (void *) FUN_003ba958(&owner_ptr->ptr_98, &owner_ptr->ptr_98, &frame.slot_64);
      item_ptr = 0;
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_ptr6, frame.slot_54);
      while (1)
      {
        if (record_ptr == 0)
          break;
        temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
        GT_STORE_P(frame.slot_74 , (void *) record_ptr);
        GT_STORE_P(frame.slot_70 , (void *) item_ptr);
        result = FUN_003b91b8(&frame.slot_54, &frame.slot_74);
        frame.slot_6c = result;
        frame.slot_40 = result;
        GT_LOAD_FN(Vcall_003bd7c8_2, GT_LOAD_P(Vtable_003bd7c8_ptr6, record_ptr->ptr_0)->ptr_4)(record_ptr);
        item_ptr = (void *) record_ptr;
        record_ptr = (void *) temp_ptr;
      }

      if ((GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_obj1, frame.slot_5c) != 0) && ((data_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_obj1, frame.slot_5c))[2]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_obj1, frame.slot_5c))[2], (void *) ((void *) (((u8 *) data_ptr) + (-1)))), data_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003bd7c8_1, GT_LOAD_P(Vtable_003bd7c8_obj1, GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_obj1, frame.slot_5c)->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_obj1, frame.slot_5c));
      }
      node_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_ptr5, frame.slot_64)) + (-0xc));
      if (((void *) node_ptr) != gen_arru32_00571298)
      {
        if (gt_gen_xadd_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_ptr5, frame.slot_64)) + (-4), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(node_ptr, frame.slot_80);
        }
      }
      FUN_003917d8(((void *) owner_ptr) + 8, object3);
      owner_ptr->u8_14 = 1;
      object->u8_0 = 1;
      object->u32_4 = 0;
      object->u32_8 = 0;
    }
    else
      if (node_ptr->s8_14 == '\0')
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_ptr3, node_ptr->ptr_10);
      if ((item_ptr == 0) || (GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_tmp6, item_ptr->ptr_4) == 0))
      {
        item_ptr = 0;
        word = 0;
      }
      else
      {
        do
        {
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_tmp6, item_ptr->ptr_4);
          if (owner_ptr == 0)
            goto label_1;
        }
        while (GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_tmp6, item_ptr->ptr_4) != owner_ptr);
        GT_STORE_P(item_ptr->ptr_4 , (void *) (((void *) owner_ptr) + 1));
        label_1:
        word = node_ptr->u32_c;

      }
      object->u32_4 = word;
      object->u8_0 = 0;
      GT_STORE_P(object->ptr_8 , (void *) ((void *) item_ptr));
      frame.slot_6c = (((u64) ((u32) GenLoadLE(&frame.slot_6c, 4, 4))) << 32) | ((u32) frame.slot_6c);
      frame.slot_40 = (((u64) ((u32) GenLoadLE(&frame.slot_40, 4, 4))) << 32) | ((u32) frame.slot_40);
      if (item_ptr != 0)
      {
        GT_STORE_P(item_ptr->ptr_4 , (void *) (GT_LOAD_P(void, item_ptr->ptr_4) + 1));
        frame.slot_6c = (((u64) ((u32) GenLoadLE(&frame.slot_6c, 4, 4))) << 32) | ((u32) frame.slot_6c);
        frame.slot_40 = (((u64) ((u32) GenLoadLE(&frame.slot_40, 4, 4))) << 32) | ((u32) frame.slot_40);
        if ((item_ptr != 0) && ((owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_tmp6, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , (LocalView_p2r9g_b14_01_003bd7c8_tmp6 *) (((u8 *) owner_ptr) + (-1))), frame.slot_6c = (((u64) ((u32) GenLoadLE(&frame.slot_6c, 4, 4))) << 32) | ((u32) frame.slot_6c), frame.slot_40 = (((u64) ((u32) GenLoadLE(&frame.slot_40, 4, 4))) << 32) | ((u32) frame.slot_40), owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003bd7c8_2, GT_LOAD_P(Vtable_003bd7c8_ptr3, item_ptr->ptr_0)->ptr_8)(item_ptr);
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bd7c8_tmp6, item_ptr->ptr_8);
          GT_STORE_P(item_ptr->ptr_8 , (LocalView_p2r9g_b14_01_003bd7c8_tmp6 *) (((u8 *) owner_ptr) + (-1)));
          if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003bd7c8_2, GT_LOAD_P(Vtable_003bd7c8_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr);
          }
        }
      }
    }
    else
    {
      object->u8_0 = 0;
      object->u32_4 = 0;
      object->u32_8 = 0;
    }
    FUN_003b8fa0(object2);
  }
  return object;
}
