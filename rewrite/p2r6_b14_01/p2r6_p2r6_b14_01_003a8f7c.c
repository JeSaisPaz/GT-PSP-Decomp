/* GT PSP EBOOT 0x003a8f7c - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003a8f7c(Arg0Object_29edd2 *object, Arg1Object_a851ab *object2, Arg1Object_a851ab *object3)
{
  u8 *object_bytes = (u8 *) object;
  LocalView_p2r6_b14_01_003a8f7c_tmp *object_ptr;
  LocalView_p2r6_b14_01_003a8f7c_ptr *item_ptr;
  object->u32_0 = object2->u32_0;
  object_ptr = GT_LOAD_P(LocalView_p2r6_b14_01_003a8f7c_tmp, object2->ptr_4);
  GT_STORE_P(object->ptr_4 , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  object->u32_8 = object2->u32_8;
  object_ptr = GT_LOAD_P(LocalView_p2r6_b14_01_003a8f7c_tmp, object2->ptr_c);
  GT_STORE_P(object->ptr_c , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  object->u32_10 = object3->u32_0;
  object_ptr = GT_LOAD_P(LocalView_p2r6_b14_01_003a8f7c_tmp, object3->ptr_4);
  GT_STORE_P(object->ptr_14 , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  object->u32_18 = object3->u32_8;
  object_ptr = GT_LOAD_P(LocalView_p2r6_b14_01_003a8f7c_tmp, object3->ptr_c);
  GT_STORE_P(object->ptr_1c , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  object->u32_20 = 0;
  item_ptr = ((void *) object) + 0x38;
  object->u32_24 = 0;
  FUN_003a8ad4(((void *) object) + 0x28);
  object_ptr = (LocalView_p2r6_b14_01_003a8f7c_tmp *) 1;
  do
  {
    object_ptr = ((void *) object_ptr) + (-1);
    FUN_003a8ad4(item_ptr);
    item_ptr = ((void *) item_ptr) + 0x10;
  }
  while (object_ptr != ((void *) ((__INTPTR_TYPE__) (-1))));
  object->u32_58 = 0;
  object->u32_5c = 0;
  FUN_003a8ad4(((void *) object) + 0x60);
  item_ptr = ((void *) object) + 0x78;
  object->u8_70 = 0;
  object_ptr = (LocalView_p2r6_b14_01_003a8f7c_tmp *) 3;
  object->u32_74 = 0;
  do
  {
    object_ptr = (LocalView_p2r6_b14_01_003a8f7c_tmp *) (((u8 *) object_ptr) + (-1));
    item_ptr->u8_d2 = 0;
    item_ptr->u32_cc = 0xffffffff;
    item_ptr->u8_d0 = 0;
    item_ptr->u8_d1 = 0;
    item_ptr = (LocalView_p2r6_b14_01_003a8f7c_ptr *) (((u8 *) item_ptr) + 212);
  }
  while (object_ptr != ((void *) ((__INTPTR_TYPE__) (-1))));
  object->u8_3c8 = 0;
  object->u32_3cc = 0;
  object->u32_8e8 = 0;
  object->u32_8e4 = 0;
  object->u32_8e0 = 0;
  object->f32_afc = GenBitsF32((u32) 0x3c888889);
  object->u8_8ec = 0;
  object->u32_b00 = 0;
  object->u32_b04 = 0;
  object->u8_b08 = 0;
  object->u8_b09 = 0;
  FUN_00097088((Arg0Object_29edd2 *) (object_bytes + 2828), object);
  FUN_0009566c((Arg0Object_29edd2 *) (object_bytes + 2836), object);
  object->u32_b2c = 1;
  GT_STORE_P(object->ptr_b24 , object);
  object->u8_b28 = 0;
  GT_STORE_P(object->ptr_b20 , (void *) gen_tbl_004be318);
  FUN_003a8b08((Arg0Object_29edd2 *) (object_bytes + 2864), object);
  object->u32_b3c = 2;
  GT_STORE_P(object->ptr_b30 , (void *) gen_tbl_004be2f8);
  FUN_003a8b08((Arg0Object_29edd2 *) (object_bytes + 2880), object);
  GT_STORE_P(object->ptr_b40 , (void *) gen_tbl_004be338);
  GT_STORE_P(object->ptr_b4c , (void *) gen_tbl_004be358);
  object->u8_b54 = 0;
  GT_STORE_P(object->ptr_b50 , object);
  object->u8_b60 = 0;
  object->u32_b64 = 0;
  GT_STORE_P(object->ptr_b5c , object);
  object->u8_b70 = 0;
  GT_STORE_P(object->ptr_b6c , object);
  object->u8_b7c = 0;
  GT_STORE_P(object->ptr_b78 , object);
  GT_STORE_P(object->ptr_b58 , (void *) gen_tbl_004be318);
  GT_STORE_P(object->ptr_b68 , (void *) gen_tbl_004be378);
  GT_STORE_P(object->ptr_b74 , (void *) gen_tbl_004be398);
  object->u32_b80 = 0;
  object->u32_b84 = 0;
  object->u32_b88 = 0;
  FUN_1eba_0034a648((Arg0Object_29edd2 *) (object_bytes + 2208));
  return;
}
