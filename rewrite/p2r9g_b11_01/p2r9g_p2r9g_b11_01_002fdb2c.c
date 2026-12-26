/* GT PSP EBOOT 0x002fdb2c - leaf helper */
#include "p2r9g_b11_01.h"
LocalView_p2r9g_b11_01_002fdb2c_ptr2 *p2r9g_p2r9g_b11_01_002fdb2c(Arg0Object_3d41b5 *value, u8 value2, u8 value3, u8 value4, u8 value5, u8 value6)
{
  Frame_002fdb2c frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 *cursor;
  u32 word;
  u32 data_word;
  LocalView_p2r9g_b11_01_002fdb2c_ptr2 *object_ptr;
  u32 field_value;
  LocalView_p2r9g_b11_01_002fdb2c_ptr2 *item_ptr;
  u32 *aux_ptr;
  LocalView_p2r9g_b11_01_002fdb2c_ptr2 *node_ptr;
  void *scan_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) ((s32) value->s16_6c));
  frame.slot_2e = 0xffff;
  frame.slot_34 = value3;
  frame.slot_33 = value4;
  frame.slot_32 = value5;
  frame.slot_31 = value6;
  frame.slot_30[0] = value2;
  GT_STORE_P(frame.slot_80[0x12] , 0);
  GT_STORE_P(frame.slot_80[0x11] , 0);
  GT_STORE_P(frame.slot_80[0x10] , 0);
  GT_STORE_P(frame.slot_80[0xf] , 0);
  GT_STORE_P(frame.slot_80[0xe] , 0);
  GT_STORE_P(frame.slot_80[0xd] , 0);
  if (scan_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, value->ptr_64);
    if (object_ptr == GT_LOAD_P(void, value->voidptr_68))
    {
      fn_str_vector_m_insert_aux_00443924(((void *) value) + 0x60, object_ptr, frame.slot_80);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, value->ptr_64);
      scan_ptr = cursor;
    }
    else
    {
      item_ptr = (void *) frame.slot_80;
      cursor = 0;
      if (object_ptr != 0)
      {
        do
        {
          word = item_ptr->u32_4;
          data_word = item_ptr->u32_8;
          field_value = item_ptr->u32_c;
          object_ptr->u32_0 = item_ptr->u32_0;
          item_ptr = ((void *) item_ptr) + 0x10;
          node_ptr = ((void *) object_ptr) + 0x10;
          object_ptr->u32_4 = word;
          object_ptr->u32_8 = data_word;
          object_ptr->u32_c = field_value;
          object_ptr = node_ptr;
        }
        while (((void *) item_ptr) != ((void *) frame.slot_30));
        node_ptr->u32_0 = item_ptr->u32_0;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, value->ptr_64);
      }
      scan_ptr = cursor + 0x54;
      GT_STORE_P(value->ptr_64 , (void *) scan_ptr);
    }
    object_ptr = scan_ptr + (-0x54);
  }
  else
  {
    object_ptr = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) scan_ptr)))
    {
      object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, value->ptr_74)->voidptr_0) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x54);
    }
    GT_STORE_P(frame.slot_bc , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, value->ptr_74));
    frame.slot_84 = 0;
    GT_STORE_P(frame.slot_b8 , 0);
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) scan_ptr)))
    {
      GT_STORE_P(frame.slot_b8 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, frame.slot_bc)->voidptr_0)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x54)));
    }
    frame.slot_94 = 0;
    frame.slot_b4 = 0;
    GT_STORE_P(frame.slot_9c , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, frame.slot_bc));
    GT_STORE_P(frame.slot_98 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, frame.slot_b8));
    GT_STORE_P(frame.slot_8c , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fdb2c_ptr2, frame.slot_bc));
    GT_STORE_P(frame.slot_88 , (void *) object_ptr);
    FUN_59ad_00442cb0(frame.slot_20, &value->s16_6c, frame.slot_c0);
    node_ptr = (void *) frame.slot_80;
    item_ptr = object_ptr;
    do
    {
      word = node_ptr->u32_4;
      data_word = node_ptr->u32_8;
      field_value = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      node_ptr = ((void *) node_ptr) + 0x10;
      aux_ptr = ((void *) item_ptr) + 0x10;
      item_ptr->u32_4 = word;
      item_ptr->u32_8 = data_word;
      item_ptr->u32_c = field_value;
      item_ptr = (void *) aux_ptr;
    }
    while (((void *) node_ptr) != ((void *) frame.slot_30));
    *aux_ptr = node_ptr->u32_0;
  }
  return object_ptr;
}
