/* GT PSP EBOOT 0x0005dfd0 - leaf helper */
#include "p3_alclean_00.h"
u32 p3al_p3_alclean_00_0005dfd0(Arg0Object_ec1fc5 *object)
{
  u16 result;
  u8 *aux_ptr;
  LocalView_p3_alclean_00_0005dfd0_tmp *object_ptr;
  u32 word;
  u32 value;
  LocalView_p3_alclean_00_0005dfd0_ptr2 *item_ptr;
  LocalView_p3_alclean_00_0005dfd0_tmp4 *node_ptr;
  LocalView_p3_alclean_00_0005dfd0_ptr3 *record_ptr;
  s32 offset;
  void *temp_ptr;
  u32 has_range;
  node_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005dfd0_tmp4, object->ptr_0);
  if (node_ptr->s8_3fdb != '\0')
  {
    FUN_0005dcb0(object, (LocalView_p3_alclean_00_NestedView_0005dfd0_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005dfd0_1, node_ptr->ptr_5ac)) + 4), node_ptr->u8_3fd8, node_ptr->u8_3fd9, node_ptr->u8_3fda, 1);
  }
  object_ptr = 0;
  aux_ptr = ((void *) node_ptr) + 0x3e98;
  do
  {
    object_ptr = ((void *) object_ptr) + 1;
    *aux_ptr = 0xff;
    aux_ptr = aux_ptr + 0x18;
  }
  while (object_ptr != ((void *) 8));
  item_ptr = ((void *) node_ptr) + 0x4120;
  word = node_ptr->u32_3e78 ^ 1;
  node_ptr->u32_3e78 = word;
  object_ptr = (LocalView_p3_alclean_00_0005dfd0_tmp *) (((u8 *) (((void *) node_ptr) + (word * 0x1c38))) + 0x600);
  temp_ptr = ((void *) object_ptr) + 8;
  FUN_00086b4c(temp_ptr, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005dfd0_1, node_ptr->ptr_5ac)->u8_27 ^ 1);
  offset = 0;
  record_ptr = ((void *) object_ptr) + 0x1578;
  GT_STORE_P(GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005dfd0_2, node_ptr->ptr_5b8)->ptr_34 , temp_ptr);
  do
  {
    if (item_ptr->s8_17 != '\0')
    {
      has_range = ((u8 *) item_ptr)[26] != 0;
      FUN_000869b8(temp_ptr, offset, ((u8 *) item_ptr) + 6, 0, has_range ? *(u32 *) (void *) (((u8 *) item_ptr) + 48) : 0xffffffff, has_range ? *(u32 *) (void *) (((u8 *) item_ptr) + 52) : 0xffffffff, 1);
      record_ptr->u32_8 = item_ptr->u32_0;
      value = item_ptr->u32_3c;
      record_ptr->u32_0 = item_ptr->u32_38;
      record_ptr->u32_4 = value;
      node_ptr = FUN_0005a41c(object, (u32) (offset * 0x50), item_ptr->u32_38, value);
      node_ptr->u16_a = 0;
      node_ptr->s8_8 = (s8) offset;
    }
    offset = offset + 1;
    item_ptr = (LocalView_p3_alclean_00_0005dfd0_ptr2 *) (((u8 *) item_ptr) + 80);
    record_ptr = (LocalView_p3_alclean_00_0005dfd0_ptr3 *) (((u8 *) record_ptr) + 0x1b0);
  }
  while (offset != 4);
  result = FUN_0005a4b8(object);
  object_ptr->u16_1c3a = result;
  return result;
}
