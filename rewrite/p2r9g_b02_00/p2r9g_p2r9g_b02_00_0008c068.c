/* GT PSP EBOOT 0x0008c068 - leaf helper */
#include "p2r9g_b02_00.h"
u32 p2r9g_p2r9g_b02_00_0008c068(Arg0Object_8f8101 *object)
{
  u8 word;
  LocalView_p2r9g_b02_00_0008c068_tmp *object_ptr;
  void *aux_ptr;
  u32 value;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  void *work_ptr;
  void *state_ptr;
  LocalView_p2r9g_b02_00_0008c068_ptr *item_ptr;
  void *value_ptr;
  s32 offset;
  void *context_ptr;
  void *target;
  void *handle;
  LocalView_p2r9g_b02_00_0008c068_tmp14 *node_ptr;
  void *cursor;
  LocalView_p2r9g_b02_00_0008c068_tmp16 *record_ptr;
  s32 delta;
  void *link;
  void *ref;
  void *item;
  void *object_1;
  void *object_2;
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp16, object->ptr_0);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, record_ptr->ptr_4);
  cursor = ((u8 *) record_ptr) - ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18));
  value = 0;
  if (cursor != 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, record_ptr->ptr_dc);
    aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_a0);
    temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_a4);
    data_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_ac);
    work_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_b4);
    state_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_bc);
    value_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_cc);
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, record_ptr->ptr_ec);
    target = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, record_ptr->ptr_f4);
    handle = cursor + ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18));
    object_ptr = (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) handle)) >> 8) & 0xff));
    object_2 = (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) handle)) >> 0x10) & 0xff));
    link = cursor + ((((((u32) ((__UINTPTR_TYPE__) aux_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 0x18));
    ref = cursor + ((((((u32) ((__UINTPTR_TYPE__) temp_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) temp_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) temp_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) temp_ptr)) >> 0x18));
    item = cursor + ((((((u32) ((__UINTPTR_TYPE__) data_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x18));
    object_1 = cursor + ((((((u32) ((__UINTPTR_TYPE__) work_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) work_ptr)) >> 0x18));
    state_ptr = cursor + ((((((u32) ((__UINTPTR_TYPE__) state_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x18));
    value_ptr = cursor + ((((((u32) ((__UINTPTR_TYPE__) value_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) value_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) value_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) value_ptr)) >> 0x18));
    context_ptr = cursor + ((((((u32) ((__UINTPTR_TYPE__) context_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) context_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) context_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) context_ptr)) >> 0x18));
    target = cursor + ((((((u32) ((__UINTPTR_TYPE__) target)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) target)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) target)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) target)) >> 0x18));
    node_ptr = (LocalView_p2r9g_b02_00_0008c068_tmp14 *) ((__INTPTR_TYPE__) (((((((u32) ((__UINTPTR_TYPE__) handle)) >> 0x18) << 0x18) | (((u32) ((__UINTPTR_TYPE__) object_2)) << 0x10)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) << 8)) | (((u32) ((__UINTPTR_TYPE__) handle)) & 0xff)));
    GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) record_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) record_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) >> 0x18))));
    GT_STORE_P(record_ptr->voidptr_a0 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) link)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) link)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) link)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) link)) >> 0x18))));
    GT_STORE_P(record_ptr->voidptr_a4 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) ref)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) ref)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) ref)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) ref)) >> 0x18))));
    GT_STORE_P(record_ptr->voidptr_ac , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) item)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) item)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) item)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) item)) >> 0x18))));
    GT_STORE_P(record_ptr->voidptr_b4 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) object_1)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) object_1)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_1)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_1)) >> 0x18))));
    GT_STORE_P(record_ptr->voidptr_bc , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) state_ptr)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x18))));
    GT_STORE_P(record_ptr->voidptr_cc , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) value_ptr)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) value_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) value_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) value_ptr)) >> 0x18))));
    GT_STORE_P(record_ptr->ptr_ec , (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) context_ptr)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) context_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) context_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) context_ptr)) >> 0x18))));
    GT_STORE_P(record_ptr->ptr_f4 , (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) target)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) target)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) target)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) target)) >> 0x18))));
    GT_STORE_P(record_ptr->ptr_dc , (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) handle)) * 0x1000000) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x10)) | (((u32) ((__UINTPTR_TYPE__) object_2)) << 8)) | (((u32) ((__UINTPTR_TYPE__) handle)) >> 0x18))));
    for (delta = 0; object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, record_ptr->ptr_d8), delta < ((s32) ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18))); delta = delta + 1)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, node_ptr->ptr_14);
      aux_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
      temp_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_8);
      data_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_c);
      object_1 = cursor + ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18));
      object_ptr = (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) object_1)) >> 8) & 0xff));
      object_2 = (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) object_1)) >> 0x10) & 0xff));
      link = cursor + ((((((u32) ((__UINTPTR_TYPE__) aux_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) aux_ptr)) >> 0x18));
      ref = cursor + ((((((u32) ((__UINTPTR_TYPE__) temp_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) temp_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) temp_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) temp_ptr)) >> 0x18));
      item = cursor + ((((((u32) ((__UINTPTR_TYPE__) data_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x18));
      item_ptr = (LocalView_p2r9g_b02_00_0008c068_ptr *) ((__INTPTR_TYPE__) (((((((u32) ((__UINTPTR_TYPE__) object_1)) >> 0x18) << 0x18) | (((u32) ((__UINTPTR_TYPE__) object_2)) << 0x10)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_1)) & 0xff)));
      offset = 0;
      GT_STORE_P(node_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) link)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) link)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) link)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) link)) >> 0x18))));
      GT_STORE_P(node_ptr->voidptr_8 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) ref)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) ref)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) ref)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) ref)) >> 0x18))));
      GT_STORE_P(node_ptr->voidptr_c , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) item)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) item)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) item)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) item)) >> 0x18))));
      GT_STORE_P(node_ptr->ptr_14 , (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) object_1)) * 0x1000000) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x10)) | (((u32) ((__UINTPTR_TYPE__) object_2)) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_1)) >> 0x18))));
      while (1)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, node_ptr->ptr_10);
        word = ((s32) ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18))) <= offset;
        offset = offset + 1;
        if (word)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, item_ptr->ptr_0);
        call_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
        object_ptr = cursor + ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18));
        object_2 = cursor + ((((((u32) ((__UINTPTR_TYPE__) call_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18));
        GT_STORE_P(item_ptr->ptr_0 , (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18))));
        GT_STORE_P(item_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) object_2)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x18))));
        item_ptr = ((void *) item_ptr) + 0x10;
      }

      node_ptr = ((void *) node_ptr) + 0x20;
    }

    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, record_ptr->ptr_ec);
    delta = 0;
    object_ptr = (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18)));
    while (1)
    {
      object_2 = (void *) GT_LOAD_P(void, record_ptr->voidptr_e8);
      word = ((s32) ((((((u32) ((__UINTPTR_TYPE__) object_2)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x18))) <= delta;
      delta = delta + 1;
      if (word)
        break;
      call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
      object_2 = cursor + ((((((u32) ((__UINTPTR_TYPE__) call_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18));
      GT_STORE_P(object_ptr->voidptr_8 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) object_2)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x18))));
      object_ptr = ((void *) object_ptr) + 0x20;
    }

    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0008c068_tmp, record_ptr->ptr_f4);
    delta = 0;
    object_ptr = (LocalView_p2r9g_b02_00_0008c068_tmp *) ((__INTPTR_TYPE__) ((((((u32) ((__UINTPTR_TYPE__) object_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18)));
    while (1)
    {
      object_2 = (void *) GT_LOAD_P(void, record_ptr->voidptr_f0);
      word = ((s32) ((((((u32) ((__UINTPTR_TYPE__) object_2)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x18))) <= delta;
      delta = delta + 1;
      if (word)
        break;
      call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
      object_2 = cursor + ((((((u32) ((__UINTPTR_TYPE__) call_ptr)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18));
      GT_STORE_P(object_ptr->voidptr_8 , (void *) ((__INTPTR_TYPE__) ((((((s32) ((__INTPTR_TYPE__) object_2)) * 0x1000000) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object_2)) >> 0x18))));
      object_ptr = ((void *) object_ptr) + 0x10;
    }

    value = 1;
  }
  return value;
}
