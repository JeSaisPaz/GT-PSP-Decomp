/* GT PSP EBOOT 0x0023be08 - leaf helper */
#include "p2r9s_b08_00.h"
u32 fn_str_mgameport_0023be08(s32 *object, void *object2)
{
  Frame_0023be08 frame;
  u16 word;
  u16 value;
  u16 data_word;
  LocalView_p2r9s_b08_00_0023be08_tmp *object_ptr;
  u32 result;
  LocalView_p2r9s_b08_00_0023be08_ptr *item_ptr;
  u32 field_value;
  u32 raw_word;
  LocalView_p2r9s_b08_00_0023be08_ptr2 *node_ptr;
  LocalView_p2r9s_b08_00_0023be08_ptr3 *record_ptr;
  u32 *aux_ptr;
  LocalView_p2r9s_b08_00_0023be08_ptr5 *owner_ptr;
  FUN_0023b76c(&frame.slot_30, object2);
  FUN_0023b988(frame.slot_2c);
  if (GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_ptr2, frame.slot_30) == 0)
  {
    FUN_00257b7c(gen_str_004a9a50);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_tmp, frame.slot_2c[0]);
  if (GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_tmp, frame.slot_2c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a9a84);
    item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_ptr2, frame.slot_30)->voidptr_14);
  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_ptr2, frame.slot_30)->voidptr_14);
  }
  result = GT_LOAD_FN(Vcall_0023be08_1, GT_LOAD_P(Vtable_0023be08_ptr, item_ptr->ptr_0)->ptr_10)(item_ptr);
  aux_ptr = ((void *) object_ptr) + 0x18;
  node_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_ptr2, frame.slot_30)) + 0x18);
  object_ptr->u32_14 = result;
  if (((((u32) ((__UINTPTR_TYPE__) node_ptr)) | ((u32) ((__UINTPTR_TYPE__) aux_ptr))) & 3) == 0)
  {
    do
    {
      owner_ptr = (void *) aux_ptr;
      record_ptr = (void *) node_ptr;
      result = record_ptr->u32_4;
      field_value = record_ptr->u32_8;
      raw_word = record_ptr->u32_c;
      owner_ptr->u32_0 = record_ptr->u32_0;
      node_ptr = ((void *) record_ptr) + 0x10;
      owner_ptr->u32_4 = result;
      owner_ptr->u32_8 = field_value;
      owner_ptr->u32_c = raw_word;
      aux_ptr = &owner_ptr->u32_10;
    }
    while (((void *) node_ptr) != ((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_ptr2, frame.slot_30)) + 0xf8)));
    result = record_ptr->u32_14;
    field_value = record_ptr->u32_18;
    owner_ptr->u32_10 = node_ptr->u32_0;
    owner_ptr->u32_14 = result;
    owner_ptr->u32_18 = field_value;
    owner_ptr->u8_1c = record_ptr->u8_1c;
  }
  else
  {
    do
    {
      owner_ptr = (void *) aux_ptr;
      record_ptr = (void *) node_ptr;
      word = record_ptr->u16_2;
      value = record_ptr->u16_4;
      data_word = record_ptr->u16_6;
      owner_ptr->u16_0 = record_ptr->u16_0;
      node_ptr = (void *) (&record_ptr->u32_8);
      owner_ptr->u16_2 = word;
      owner_ptr->u16_4 = value;
      owner_ptr->u16_6 = data_word;
      aux_ptr = (void *) (&owner_ptr->u16_8);
    }
    while (((void *) node_ptr) != ((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_ptr2, frame.slot_30)) + 0x100)));
    word = record_ptr->u16_a;
    owner_ptr->u16_8 = node_ptr->u16_0;
    owner_ptr->u16_a = word;
    owner_ptr->u8_c = record_ptr->u8_c;
  }
  if (((void *) object) != frame.slot_2c)
  {
    FUN_00257ad8(object, GT_LOAD_P(LocalView_p2r9s_b08_00_0023be08_tmp, frame.slot_2c[0]));
  }
  FUN_002579ec(frame.slot_2c);
  return FUN_002579ec(&frame.slot_30);
}
