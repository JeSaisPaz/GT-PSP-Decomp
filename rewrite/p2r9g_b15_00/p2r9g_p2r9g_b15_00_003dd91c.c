/* GT PSP EBOOT 0x003dd91c - leaf helper */
#include "p2r9g_b15_00.h"
u32 p2r9g_p2r9g_b15_00_003dd91c(VtableObject_p2r9g_b15_00_004c13f8 *object, VtableObject_p2r9g_b15_00_004c13f8 *object2, VtableObject_p2r9g_b15_00_004c13f8 *object3, void *value4)
{
  Frame_003dd91c frame;
  LocalView_p2r9g_b15_00_003dd91c_ptr *object_ptr;
  u32 *aux_ptr;
  s32 state;
  void *temp_ptr;
  u32 word;
  void *call_ptr;
  void *data_ptr;
  LocalView_p2r9g_b15_00_003dd91c_ptr4 *item_ptr;
  u32 *work_ptr;
  void *state_ptr;
  LocalView_p2r9g_b15_00_003dd91c_tmp6 *node_ptr;
  u32 value;
  word = 0;
  GT_STORE_P(frame.slot_40 , (void *) ((GenCode ) GT_LOAD_P(void, object3->voidptr_0)));
  value = object3->u32_4;
  if (object->s32_0 != 0)
  {
    FUN_00330888(object->s32_0 + 0x6c);
    node_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dd91c_ptr, node_ptr->ptr_98);
    work_ptr = (void *) (&node_ptr->ptr_98);
    item_ptr = (void *) work_ptr;
    if (((void *) object_ptr) != work_ptr)
    {
      state_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      do
      {
        data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object_ptr->ptr_8) + (-0xc))));
        frame.slot_50 = (u32) ((__UINTPTR_TYPE__) data_ptr);
        call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) state_ptr) + (-0xc))));
        GT_STORE_P(((GT_PTR32(void) *) frame.slot_4c)[0], (void *) call_ptr);
        aux_ptr = (void *) frame.slot_4c;
        if (data_ptr <= call_ptr)
        {
          aux_ptr = &frame.slot_50;
        }
        state = FUN_a961_00332170(GT_LOAD_P(u8, object_ptr->ptr_8), state_ptr, *aux_ptr);
        if (state == 0)
        {
          item_ptr = (void *) object_ptr;
          if (data_ptr == call_ptr)
            break;
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dd91c_ptr, object_ptr->ptr_0);
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dd91c_ptr, object_ptr->ptr_0);
        }
        item_ptr = (void *) object_ptr;
      }
      while (((void *) work_ptr) != object_ptr);
    }
    if (((void *) (&node_ptr->ptr_98)) == item_ptr)
    {
      word = 0;
    }
    else
      if (item_ptr->s8_14 == '\0')
    {
      if ((value & 1) == 0)
      {
        temp_ptr = (void *) GT_LOAD_FN(GenCode, frame.slot_40);
      }
      else
      {
        temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((GenCode ) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_FN(GenCode, frame.slot_40))) + (*((s32 *) (value4 + (((s32) value) >> 1)))))))));
      }
      word = 1;
      ((FnPtr_003dd91c_ptr3_0) temp_ptr)((((s32) value) >> 1) + value4);
    }
    else
    {
      object_ptr = (void *) FUN_0035e344(0x14);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c28c0);
      GT_STORE_P(object_ptr->ptr_8 , (void *) value4);
      object_ptr->u32_10 = value;
      object_ptr->u32_4 = 0;
      GT_STORE_P(object_ptr->ptr_c , (void *) GT_LOAD_FN(GenCode, frame.slot_40));
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003dd91c_ptr, item_ptr->ptr_1c);
      GT_STORE_P(item_ptr->ptr_1c , (void *) object_ptr);
      if (node_ptr == 0)
      {
        GT_STORE_P(item_ptr->ptr_18 , (void *) object_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
      }
      object_ptr->u32_4 = 0;
      word = 1;
      item_ptr->u32_20 = item_ptr->u32_20 + 1;
    }
    FUN_003b8fa0(object);
  }
  return word;
}
