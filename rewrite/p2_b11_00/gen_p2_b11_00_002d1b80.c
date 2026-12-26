/* GT PSP EBOOT 0x002d1b80 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002d1b80(Arg0Object_8e4420 *object)
{
  u32 *aux_ptr;
  LocalView_p2_b11_00_002d1b80_ptr2 *object_ptr;
  LocalView_p2_b11_00_002d1b80_ptr3 *item_ptr;
  s32 offset;
  FUN_002d3cc0(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004d2ea0);
  thunk_FUN_0031bd24(((void *) object) + 0x48, object);
  object->u8_10c = 0;
  offset = 0;
  aux_ptr = ((void *) object) + 0x54;
  object_ptr = (void *) object;
  item_ptr = (void *) object;
  do
  {
    offset = offset + 1;
    object_ptr->u32_54 = 0xffffffff;
    object_ptr->u32_58 = 0xffffffff;
    object_ptr = ((void *) object_ptr) + 8;
    GT_STORE_P(item_ptr->ptr_4 , aux_ptr);
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 8);
    item_ptr = ((void *) item_ptr) + 0x10;
  }
  while (offset != 2);
  offset = 0;
  object_ptr = (void *) object;
  item_ptr = (void *) object;
  do
  {
    offset = offset + 1;
    item_ptr->u8_64 = 0;
    item_ptr = (LocalView_p2_b11_00_002d1b80_ptr3 *) (((u8 *) item_ptr) + 1);
    object_ptr->u32_84 = 0xffffffff;
    object_ptr = ((void *) object_ptr) + 4;
  }
  while (offset != 0x20);
  object->f32_104 = GenBitsF32((u32) 0x3f800000);
  object->u32_108 = 0;
  return;
}
