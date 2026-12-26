/* GT PSP EBOOT 0x00070c04 - leaf helper */
#include "p2r9g_b01_00.h"
u32 fn_str_scene_texset_s_00070c04(Arg0Object_224b4b *value, u32 value2, u8 *object3)
{
  Frame_00070c04 frame;
  u8 state;
  LocalView_p2r9g_b01_00_00070c04_ptr *object_ptr;
  LocalView_p2r9g_b01_00_00070c04_ptr2 *item_ptr;
  u32 result;
  LocalView_p2r9g_b01_00_00070c04_tmp2 *node_ptr;
  LocalView_p2r9g_b01_00_00070c04_ptr3 *record_ptr;
  void *cursor;
  void *aux_ptr;
  u8 *temp_ptr;
  void *scan_ptr;
  s8 buffer[128];
  if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr, value->ptr_14)->u16_26 & 1) != 0)
  {
    object_ptr = (void *) FUN_0035e344(0x68);
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004bbb30);
    item_ptr = ((void *) object_ptr) + 0xc;
    object_ptr->u32_4 = 0;
    node_ptr = (LocalView_p2r9g_b01_00_00070c04_tmp2 *) ((__INTPTR_TYPE__) 2);
    object_ptr->u32_8 = 0;
    do
    {
      node_ptr = ((void *) node_ptr) + (-1);
      GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) gen_arru8_005712a4));
      item_ptr = (void *) (&item_ptr->u32_4);
    }
    while (node_ptr != 0);
    item_ptr = ((void *) object_ptr) + 0x14;
    node_ptr = (LocalView_p2r9g_b01_00_00070c04_tmp2 *) ((__INTPTR_TYPE__) 1);
    do
    {
      node_ptr = ((void *) node_ptr) + (-1);
      item_ptr->u32_0 = 0;
      item_ptr->u32_4 = 0;
      item_ptr = ((void *) item_ptr) + 8;
    }
    while (node_ptr != ((void *) ((__INTPTR_TYPE__) (-1))));
    object_ptr->u8_24 = 0;
    object_ptr->u8_25 = 0;
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004bbaf0);
    object_ptr->u32_24 = object_ptr->u32_24 & 0xfffeffff;
    GT_STORE_P(frame.slot_23c , (void *) FUN_0035e344(0x10));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr3, frame.slot_23c)->ptr_0 , (Vtable_00070c04_ptr3 *) gen_tbl_004bbbb0);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr3, frame.slot_23c))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr3, frame.slot_23c))[3], (void *) ((void *) object_ptr));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr3, frame.slot_23c))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    FUN_0038a380(&frame.slot_23c, object_ptr, object_ptr);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr3, value->ptr_18);
    GT_STORE_P(value->ptr_14 , (void *) object_ptr);
    GT_STORE_P(value->ptr_18 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr3, frame.slot_23c));
    GT_STORE_P(frame.slot_23c , (void *) record_ptr);
    if ((record_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b01_00_00070c04_tmp2 *) (((u8 *) node_ptr) + (-1))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_00070c04_1, GT_LOAD_P(Vtable_00070c04_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_tmp2, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b01_00_00070c04_tmp2 *) (((u8 *) node_ptr) + (-1)));
      if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00070c04_1, GT_LOAD_P(Vtable_00070c04_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
      }
    }
  }
  frame.slot_1f8[0] = 0;
  frame.slot_218[0] = 0;
  frame.slot_238[0] = 0;
  state = *object3;
  node_ptr = 0;
  if (state == '\0')
  {
    scan_ptr = 0;
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) (-1));
    cursor = node_ptr;
    node_ptr = (LocalView_p2r9g_b01_00_00070c04_tmp2 *) ((__INTPTR_TYPE__) (-1));
    do
    {
      if (state == ':')
      {
        aux_ptr = cursor;
      }
      if (state == '%')
      {
        node_ptr = cursor;
      }
      cursor = ((u8 *) cursor) + 1;
      state = object3[(__UINTPTR_TYPE__) cursor];
    }
    while (state != '\0');
    if (((s32) ((__UINTPTR_TYPE__) aux_ptr)) < 0)
    {
      scan_ptr = 0;
    }
    else
    {
      FUN_00375a88(frame.slot_238, object3, aux_ptr);
      scan_ptr = ((u8 *) aux_ptr) + 1;
      frame.slot_238[(__UINTPTR_TYPE__) aux_ptr] = 0;
    }
    if (((s32) ((__UINTPTR_TYPE__) node_ptr)) < 0)
    {
      node_ptr = (LocalView_p2r9g_b01_00_00070c04_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) scan_ptr)));
      goto label_1;
    }
    FUN_c4f7_00375a88(frame.slot_218, (u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) object3)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))) + 1)), (((u8 *) cursor) - ((u8 *) node_ptr)) + (-1));
    frame.slot_218[(((u8 *) cursor) - ((u8 *) node_ptr)) + (-1)] = 0;
  }
  node_ptr = (LocalView_p2r9g_b01_00_00070c04_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) node_ptr) - ((u8 *) scan_ptr)));
  label_1:
  FUN_6016_00375a88(frame.slot_1f8, ((u32) ((__UINTPTR_TYPE__) object3)) + scan_ptr, node_ptr);

  frame.slot_1f8[(__UINTPTR_TYPE__) node_ptr] = 0;
  node_ptr = (void *) FUN_00331fd8(frame.slot_238, gen_arru8_0049b99c);
  temp_ptr = 0;
  if (node_ptr == 0)
  {
    object3 = (void *) buffer;
    FUN_00333640(object3, gen_str_0049b9a4, frame.slot_1f8);
    node_ptr = (void *) FUN_00066f64(value2);
    if (node_ptr != 0)
    {
      temp_ptr = (void *) frame.slot_b8;
      FUN_00333640(temp_ptr, gen_str_0049b9b8, frame.slot_1f8);
    }
  }
  GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr, value->ptr_14)->u32_24 = GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr, value->ptr_14)->u32_24 | 0x10000;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr, value->ptr_14);
  result = FUN_000670a4(value2);
  node_ptr->u32_8 = result;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr, value->ptr_14);
  result = FUN_000670c8(value2, 0);
  node_ptr->u32_4 = result;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00070c04_ptr, value->ptr_14);
  if (temp_ptr == 0)
  {
    node_ptr->u8_24 = 1;
    result = FUN_00331f60(object3);
    fn_str_basic_string_assign_003905c4((LocalView_p2r9g_b01_00_00070c04_tmp2 *) (((u8 *) node_ptr) + 0xc), object3, result);
  }
  else
  {
    node_ptr->u8_24 = 2;
    result = FUN_00331f60(temp_ptr);
    fn_str_basic_string_assign_003905c4((LocalView_p2r9g_b01_00_00070c04_tmp2 *) (((u8 *) node_ptr) + 0xc), temp_ptr, result);
    result = FUN_00331f60(object3);
    fn_str_basic_string_assign_003905c4(((void *) node_ptr) + 0x10, object3, result);
  }
  FUN_00395268((void *) (((Arg0Object_224b4b *) ((void *) value + 0x14))));
  FUN_00067c14(value2);
  return 1;
}
