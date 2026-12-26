/* GT PSP EBOOT 0x002ccc9c - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002ccc9c(Arg0Object_6b3bae *object, u32 *object2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  Frame_002ccc9c frame;
  s32 *aux_ptr;
  LocalView_p2r9g_b11_00_002ccc9c_ptr2 *object_ptr;
  u32 result;
  void *temp_ptr;
  u32 call_result;
  u32 *call_ptr;
  void *data_ptr;
  s32 offset;
  s32 state;
  s8 *work_ptr;
  s32 word;
  LocalView_p2r9g_b11_00_002ccc9c_ptr5 *item_ptr;
  LocalView_p2r9g_b11_00_002ccc9c_ptr6 *node_ptr;
  LocalView_p2r9g_b11_00_002ccc9c_ptr7 *record_ptr;
  void *state_ptr;
  u32 out_value;
  void *value_ptr;
  u8 *object2_bytes = (u8 *) object2;
  GT_STORE_P(frame.slot_40 , (void *) (((void *) object) + 4));
  GT_LOAD_FN(Vcall_002ccc9c_1, GT_LOAD_P(Vtable_002ccc9c_object, object->ptr_0)->ptr_6c)(object, object2, gt_ptr_from_u32(value3), value4, value5, value6);
  FUN_00330888(GT_LOAD_P(s32, frame.slot_40));
  offset = 0;
  do
  {
    object_ptr = (LocalView_p2r9g_b11_00_002ccc9c_ptr2 *) (((u8 *) frame.slot_140) + offset);
    call_ptr = (u32 *) (((u8 *) frame.slot_120) + offset);
    offset = offset + 4;
    GT_STORE_P(object_ptr->ptr_0 , 0);
    *call_ptr = 0;
  }
  while (offset != 0x20);
  state_ptr = 0;
  offset = 0;
  object_ptr = (void *) object2;
  do
  {
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002ccc9c_1, object_ptr->ptr_0)) == 0)
      break;
    if (GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002ccc9c_1, object_ptr->ptr_0)->s8_0 != '\0')
    {
      FUN_0030ac60(frame.slot_c0, (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002ccc9c_1, object_ptr->ptr_0)));
      item_ptr = (void *) frame.slot_c0;
      aux_ptr = (void *) frame.slot_100;
      do
      {
        record_ptr = (void *) aux_ptr;
        node_ptr = (void *) item_ptr;
        data_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
        state = node_ptr->s32_8;
        word = node_ptr->s32_c;
        record_ptr->s32_0 = node_ptr->s32_0;
        item_ptr = ((void *) node_ptr) + 0x10;
        GT_STORE_P(record_ptr->ptr_4 , (void *) data_ptr);
        record_ptr->s32_8 = state;
        record_ptr->s32_c = word;
        aux_ptr = &record_ptr->s32_10;
      }
      while (((void *) item_ptr) != ((s32 *) (((u8 *) frame.slot_c0) + 48)));
      data_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      state = node_ptr->s32_14;
      record_ptr->s32_18 = node_ptr->s32_18;
      GT_STORE_P(record_ptr->ptr_10 , (void *) data_ptr);
      record_ptr->s32_14 = state;
      if (((u32 *) frame.slot_100)[0] == 0)
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((u32 *) frame.slot_100)[4] + 0x7fU)) & 0xffffff80));
        GT_STORE_P(*((GT_PTR32(void) *) (((u8 *) frame.slot_120) + offset)), temp_ptr);
        state_ptr = (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) state_ptr) + (u32) (__UINTPTR_TYPE__) temp_ptr))) + 0x80;
      }
    }
    offset = offset + 4;
    object_ptr = (LocalView_p2r9g_b11_00_002ccc9c_ptr2 *) (object2_bytes + offset);
  }
  while (offset != 0x20);
  if (state_ptr != 0)
  {
    result = FUN_0032a0b0();
    temp_ptr = (void *) FUN_00331418();
    out_value = 0;
    if ((state_ptr < temp_ptr) && (((((u8 *) temp_ptr) - ((u8 *) state_ptr)) >> 1) != 0))
    {
      out_value = FUN_00331da0((u32) ((((u8 *) temp_ptr) - ((u8 *) state_ptr)) >> 1));
    }
    offset = 0;
    object_ptr = (void *) object2;
    do
    {
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002ccc9c_1, object_ptr->ptr_0)) == 0)
        break;
      if ((GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002ccc9c_1, object_ptr->ptr_0)->s8_0 != '\0') && ((*((s32 *) (((u8 *) frame.slot_120) + offset))) != 0))
      {
        call_result = FUN_00311490(*((s32 *) (((u8 *) frame.slot_120) + offset)), 1);
        *((u32 *) (((u8 *) frame.slot_140) + offset)) = call_result;
      }
      offset = offset + 4;
      object_ptr = (LocalView_p2r9g_b11_00_002ccc9c_ptr2 *) (object2_bytes + offset);
    }
    while (offset != 0x20);
    FUN_00331254(out_value);
    FUN_0032a0a4(result);
  }
  offset = 0;
  do
  {
    work_ptr = GT_LOAD_P(s8, *((GT_PTR32(s8) *) (object2_bytes + offset)));
    object->s32_74 = 0;
    if (work_ptr == 0)
      break;
    if (((*work_ptr) != '\0') && ((*((s32 *) (((u8 *) frame.slot_120) + offset))) != 0))
    {
      FUN_0030c170(frame.slot_80, work_ptr, *((u32 *) (((u8 *) frame.slot_140) + offset)), *((s32 *) (((u8 *) frame.slot_120) + offset)), 1);
      item_ptr = (void *) frame.slot_80;
      aux_ptr = (void *) frame.slot_100;
      do
      {
        record_ptr = (void *) aux_ptr;
        node_ptr = (void *) item_ptr;
        data_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
        state = node_ptr->s32_8;
        word = node_ptr->s32_c;
        record_ptr->s32_0 = node_ptr->s32_0;
        item_ptr = ((void *) node_ptr) + 0x10;
        GT_STORE_P(record_ptr->ptr_4 , (void *) data_ptr);
        record_ptr->s32_8 = state;
        record_ptr->s32_c = word;
        aux_ptr = &record_ptr->s32_10;
      }
      while (((void *) item_ptr) != ((s32 *) (((u8 *) frame.slot_80) + 48)));
      data_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_18);
      state = item_ptr->s32_0;
      record_ptr->s32_14 = node_ptr->s32_14;
      GT_STORE_P(record_ptr->ptr_18 , (void *) data_ptr);
      record_ptr->s32_10 = state;
      value_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_100)[8]);
      GT_STORE_P(object->ptr_74 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_100)[8]));
      state = FUN_fix7dea33_002f2ce8(((u32 *) frame.slot_100)[8]);
      if (state != 0)
      {
        FUN_002f371c(value_ptr, 0);
        FUN_002f3b0c(value_ptr, 0xffffffff);
      }
    }
    offset = offset + 4;
    object = ((void *) object) + 4;
  }
  while (offset != 0x20);
  return FUN_00330b24(GT_LOAD_P(s32, frame.slot_40));
}
