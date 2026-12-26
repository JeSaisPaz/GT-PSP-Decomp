/* GT PSP EBOOT 0x003bdcb4 - leaf helper */
#include "p2_b14_01.h"
void gen_p2_b14_01_003bdcb4(Arg0Object_682b06 *object, Arg1Object_9eba0d *object2)
{
  Frame_003bdcb4 frame;
  u32 *aux_ptr;
  s32 state;
  s32 *temp_ptr;
  LocalView_p2_b14_01_003bdcb4_ptr3 *object_ptr;
  u32 status;
  s32 *call_ptr;
  u32 mode;
  LocalView_p2_b14_01_003bdcb4_ptr5 *item_ptr;
  u32 *data_ptr;
  void *work_ptr;
  LocalView_p2_b14_01_003bdcb4_tmp5 *node_ptr;
  u64 result;
  if (object->s32_0 != 0)
  {
    FUN_a7cb_00330888(object->s32_0 + 0x6c);
    node_ptr = GT_LOAD_P(void, object->voidptr_0);
    data_ptr = (void *) (&node_ptr->ptr_98);
    object_ptr = (void *) data_ptr;
    if (((void *) GT_LOAD_P(LocalView_p2_b14_01_003bdcb4_ptr3, node_ptr->ptr_98)) != data_ptr)
    {
      work_ptr = GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = GT_LOAD_P(LocalView_p2_b14_01_003bdcb4_ptr3, node_ptr->ptr_98);
      do
      {
        mode = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_8) + (-0xc)));
        frame.slot_50 = mode;
        status = *((u32 *) (((u8 *) work_ptr) + (-0xc)));
        frame.slot_4c = status;
        aux_ptr = &frame.slot_4c;
        if (mode <= status)
        {
          aux_ptr = &frame.slot_50;
        }
        state = FUN_a961_00332170(GT_LOAD_P(u8, object_ptr->ptr_8), work_ptr, *aux_ptr);
        if (state == 0)
        {
          if (mode == status)
            break;
          object_ptr = GT_LOAD_P(LocalView_p2_b14_01_003bdcb4_ptr3, object_ptr->ptr_0);
        }
        else
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b14_01_003bdcb4_ptr3, object_ptr->ptr_0);
        }
      }
      while (((void *) data_ptr) != object_ptr);
    }
    if (((void *) (&node_ptr->ptr_98)) != object_ptr)
    {
      object_ptr->u8_14 = 0;
      temp_ptr = 0;
      item_ptr = GT_LOAD_P(LocalView_p2_b14_01_003bdcb4_ptr5, object_ptr->ptr_18);
      while (item_ptr != 0)
      {
        call_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
        GT_STORE_P(frame.slot_48 , item_ptr);
        GT_STORE_P(frame.slot_44 , temp_ptr);
        result = FUN_003b91b8(&object_ptr->ptr_18, &frame.slot_48);
        frame.slot_40 = result;
        frame.slot_30 = result;
        GT_LOAD_FN(Vcall_003bdcb4_1, GT_LOAD_P(Vtable_003bdcb4_ptr5, item_ptr->ptr_0)->ptr_4)(item_ptr);
        temp_ptr = (void *) item_ptr;
        item_ptr = (void *) call_ptr;
      }

    }
    FUN_003b8fa0(object);
  }
  return;
}
