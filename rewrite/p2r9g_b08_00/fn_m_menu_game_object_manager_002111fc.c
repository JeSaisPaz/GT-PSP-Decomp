/* GT PSP EBOOT 0x002111fc - leaf helper */
#include "p2r9g_b08_00.h"
void fn_m_menu_game_object_manager_002111fc(void *value)
{
  Frame_002111fc frame;
  u32 word;
  LocalView_p2r9g_b08_00_002111fc_ptr *object_ptr;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  LocalView_p2r9g_b08_00_002111fc_ptr3 *item_ptr;
  LocalView_p2r9g_b08_00_002111fc_ptr3 *node_ptr;
  u32 *aux_ptr;
  object_ptr = (void *) FUN_00257c20(0x1b0, 4);
  FUN_00226154(object_ptr);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cc4b0);
  FUN_00216914(((void *) object_ptr) + 0x18);
  FUN_00324d34(((void *) object_ptr) + 0xac);
  FUN_00324d34(((void *) object_ptr) + 0xd8);
  node_ptr = (void *) gen_arru32_0048a2b0;
  aux_ptr = (u32 *) (((u8 *) object_ptr) + 0x10d);
  object_ptr->u32_104 = 0;
  object_ptr->u32_108 = 0;
  object_ptr->u8_10c = 0;
  item_ptr = (void *) aux_ptr;
  if ((((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 3) == 0)
  {
    do
    {
      data_word = node_ptr->u32_4;
      field_value = node_ptr->u32_8;
      raw_word = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      node_ptr = ((void *) node_ptr) + 0x10;
      item_ptr->u32_4 = data_word;
      item_ptr->u32_8 = field_value;
      item_ptr->u32_c = raw_word;
      item_ptr = ((void *) item_ptr) + 0x10;
    }
    while (((void *) node_ptr) != (gen_arru32_0048a2b0 + 0x20));
  }
  else
  {
    do
    {
      data_word = node_ptr->u32_4;
      field_value = node_ptr->u32_8;
      item_ptr->u32_0 = node_ptr->u32_0;
      item_ptr->u32_4 = data_word;
      data_word = node_ptr->u32_c;
      node_ptr = ((void *) node_ptr) + 0x10;
      item_ptr->u32_8 = field_value;
      item_ptr->u32_c = data_word;
      item_ptr = (LocalView_p2r9g_b08_00_002111fc_ptr3 *) (((u8 *) item_ptr) + 16);
    }
    while (((void *) node_ptr) != (gen_arru32_0048a2b0 + 0x20));
  }
  data_word = gen_data_0048a294;
  object_ptr->u32_18d = gen_data_0048a290;
  field_value = gen_data_0048a298;
  object_ptr->u32_191 = data_word;
  data_word = gen_data_0048a29c;
  object_ptr->u32_195 = field_value;
  raw_word = gen_data_0048a2a4;
  field_value = gen_data_0048a2a0;
  object_ptr->u32_199 = data_word;
  word = gen_data_0048a2ac;
  data_word = gen_data_0048a2a8;
  object_ptr->u32_19d = field_value;
  object_ptr->u32_1a1 = raw_word;
  object_ptr->u32_1a5 = data_word;
  object_ptr->u32_1a9 = word;
  FUN_00332018(aux_ptr, 0, 0x80);
  FUN_deaa_00332018(((u8 *) object_ptr) + 0x18d, 0, 0x20);
  FUN_00378830(aux_ptr, gen_str_004a5a84, 0x80);
  GT_STORE_P(object_ptr->ptr_14 , (LocalView_p2r9g_b08_00_002111fc_ptr *) (((u8 *) object_ptr) + 24));
  GT_STORE_P(frame.slot_30[0] , (void *) object_ptr);
  thunk_FUN_00257ab8(value, frame.slot_30);
  return;
}
