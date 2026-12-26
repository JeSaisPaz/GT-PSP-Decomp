/* GT PSP EBOOT 0x000825c8 - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_000825c8(Arg0Object_0deee9 *value)
{
  LocalView_p2r9s_b02_00_000825c8_ptr *object_ptr;
  LocalView_p2r9s_b02_00_000825c8_ptr2 *item_ptr;
  LocalView_p2r9s_b02_00_000825c8_ptr3 *node_ptr;
  s32 offset;
  s32 delta;
  u8 *aux_ptr;
  GT_STORE_P(value->ptr_50 , (void *) gen_tbl_004bd798);
  value->u32_40 = 0;
  value->u32_44 = 0;
  value->u32_48 = 0;
  value->u32_4c = 0;
  value->u32_60 = 0;
  value->u32_64 = value->u32_64 & 0xfffffffc;
  object_ptr = (void *) FUN_0035e344(0xec);
  GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) gen_tbl_004bd800));
  item_ptr = ((void *) object_ptr) + 0xc;
  object_ptr->u32_4 = 0;
  offset = 2;
  object_ptr->u32_8 = 0;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) gen_arru8_005712a4));
    item_ptr = (void *) (&item_ptr->u32_4);
  }
  while (offset != 0);
  item_ptr = ((void *) object_ptr) + 0x14;
  offset = 1;
  do
  {
    offset = offset + (-1);
    item_ptr->u32_0 = 0;
    item_ptr->u32_4 = 0;
    item_ptr = (void *) (&item_ptr->u32_8);
  }
  while (offset != (-1));
  object_ptr->u8_24 = 0;
  object_ptr->u8_25 = 0;
  GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) gen_tbl_004bd7c0));
  object_ptr->u32_24 = object_ptr->u32_24 & 0xfffeffff;
  GT_STORE_P(value->ptr_68 , (void *) object_ptr);
  item_ptr = (void *) FUN_0035e344(0x10);
  GT_STORE_P(item_ptr->ptr_0 , (void *) ((void *) gen_tbl_004bd840));
  item_ptr->u32_4 = 1;
  item_ptr->u32_8 = 1;
  GT_STORE_P(item_ptr->ptr_c , (void *) object_ptr);
  GT_STORE_P(value->ptr_6c , (void *) item_ptr);
  FUN_0038a380(&value->ptr_6c, object_ptr, object_ptr);
  value->f32_160 = GenBitsF32((u32) 0x40400000);
  value->u32_78 = (value->u32_78 & 0xffff1000) | 0x1000;
  offset = 0;
  object_ptr = ((void *) value) + 0x198;
  value->f32_168 = GenBitsF32((u32) 0x3c888889);
  value->f32_170 = GenBitsF32((u32) 0x3f800000);
  GT_STORE_P(value->ptr_188 , (void *) gen_arru8_005712a4);
  value->u32_70 = 0;
  value->u32_74 = 0;
  value->u16_7a = 0;
  value->u16_9a = 0;
  value->u32_15c = 0;
  value->u32_164 = 0;
  value->u32_16c = 0;
  GT_STORE_P(value->ptr_184 , (void *) gen_arru8_005712a4);
  value->u32_18c = 0;
  value->u32_190 = 0;
  value->u32_194 = 0;
  do
  {
    offset = offset + 1;
    object_ptr->u32_0 = 0;
    object_ptr = (LocalView_p2r9s_b02_00_000825c8_ptr *) (((u8 *) object_ptr) + 4);
  }
  while (offset != 0x20);
  aux_ptr = ((u8 *) value) + 0x2b8;
  offset = 0x10;
  do
  {
    *aux_ptr = 0;
    delta = 0;
    node_ptr = (void *) aux_ptr;
    do
    {
      delta = delta + 1;
      node_ptr->u16_2 = 0xffff;
      node_ptr = (LocalView_p2r9s_b02_00_000825c8_ptr3 *) (((u8 *) node_ptr) + 2);
    }
    while (delta != 2);
    offset = offset + (-1);
    aux_ptr = aux_ptr + 6;
  }
  while (offset != 0);
  FUN_0034a648(value);
  fn_str_basic_string_assign_003905c4((Arg0Object_0deee9 *) (((u8 *) value) + 0x188), gen_arrs8_00485a48, 0);
  FUN_00080da0(value, 1);
  offset = 0;
  do
  {
    offset = offset + 1;
    value->u32_174 = 0;
    value->u32_17c = 0;
    value = (Arg0Object_0deee9 *) (((u8 *) value) + 4);
  }
  while (offset != 2);
  return;
}
