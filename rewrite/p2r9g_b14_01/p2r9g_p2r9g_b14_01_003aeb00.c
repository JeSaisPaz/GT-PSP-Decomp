/* GT PSP EBOOT 0x003aeb00 - leaf helper */
#include "p2r9g_b14_01.h"
s32 *p2r9g_p2r9g_b14_01_003aeb00(Arg0Object_e295ef *value, s32 *object2, Arg2Object_06cfc3 *object3)
{
  Frame_003aeb00 frame;
  LocalView_p2r9g_b14_01_003aeb00_ptr *object_ptr;
  LocalView_p2r9g_b14_01_003aeb00_tmp *item_ptr;
  LocalView_p2r9g_b14_01_003aeb00_tmp2 *node_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b14_01_003aeb00_ptr2 *record_ptr;
  Arg2Object_06cfc3 *owner_ptr;
  u32 *temp_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 2;
  GT_STORE_P(frame.slot_3c , (void *) (&value->s32_4));
  owner_ptr = (void *) object2;
  GT_STORE_P(frame.slot_40 , (void *) object3);
  if (0 < state)
  {
    offset = 0;
    do
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp, object3->ptr_0);
      if (item_ptr == 0)
      {
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp, owner_ptr->ptr_0);
      }
      else
      {
        item_ptr->s32_10 = item_ptr->s32_10 + 1;
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp, owner_ptr->ptr_0);
      }
      GT_STORE_P(owner_ptr->ptr_0 , (void *) item_ptr);
      if ((record_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp, record_ptr->ptr_10), GT_STORE_P(record_ptr->ptr_10 , (void *) (((void *) item_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) item_ptr) + (-1))) == 0)))
      {
        temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_c);
        item_ptr = (void *) FUN_003adf48();
        frame.slot_4c[0] = 4;
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp2, item_ptr->ptr_34);
        if (node_ptr == 0)
        {
          aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
          label_1:
          object_ptr = (void *) FUN_003add0c(aux_ptr, item_ptr->u32_28, frame.slot_4c, gen_code_003adb40);

          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp2, object_ptr->ptr_0);
          GT_STORE_P(item_ptr->ptr_34 , (void *) node_ptr);
        }
        else
          if (node_ptr->s32_10 != 4)
        {
          aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
          goto label_1;
        }
        if (temp_ptr != 0)
        {
          node_ptr->s32_1c = node_ptr->s32_1c + (-1);
          *temp_ptr = node_ptr->u32_c;
          GT_STORE_P(node_ptr->ptr_c , (void *) ((void *) temp_ptr));
        }
        record_ptr->u32_c = 0;
        FUN_003adff0(record_ptr);
        item_ptr = (void *) FUN_003adf48();
        frame.slot_4c[0] = 0x14;
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp2, item_ptr->ptr_34);
        if (node_ptr == 0)
        {
          aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
          label_2:
          object_ptr = (void *) FUN_003add0c(aux_ptr, item_ptr->u32_28, frame.slot_4c, gen_code_003adb40);

          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003aeb00_tmp2, object_ptr->ptr_0);
          GT_STORE_P(item_ptr->ptr_34 , (void *) node_ptr);
        }
        else
          if (node_ptr->s32_10 != 0x14)
        {
          aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
          goto label_2;
        }
        if (record_ptr != 0)
        {
          node_ptr->s32_1c = node_ptr->s32_1c + (-1);
          record_ptr->u32_0 = node_ptr->u32_c;
          GT_STORE_P(node_ptr->ptr_c , (void *) ((void *) record_ptr));
        }
      }
      offset = offset + 1;
      object3 = ((void *) object3) + 4;
      owner_ptr = ((void *) owner_ptr) + 4;
    }
    while (state != offset);
  }
  FUN_fixc9b04e_003ae4b0(owner_ptr, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003aeb00_1, frame.slot_3c)->voidptr_0), frame.slot_50);
  value->u32_4 = value->s32_4 - ((((u8 *) GT_LOAD_P(Arg2Object_06cfc3, frame.slot_40)) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}
