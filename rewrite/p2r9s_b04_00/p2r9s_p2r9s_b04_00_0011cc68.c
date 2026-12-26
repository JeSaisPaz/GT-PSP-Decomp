/* GT PSP EBOOT 0x0011cc68 - leaf helper */
#include "p2r9s_b04_00.h"
void p2r9s_p2r9s_b04_00_0011cc68(Arg0Object_8aebe3 *object, u32 value2, u32 value3, u32 value4)
{
  u32 *aux_ptr;
  s32 offset;
  u8 *object_bytes = (u8 *) object;
  (void) value2;
  offset = 2;
  FUN_00121fe4(object, value2);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1ee0);
  aux_ptr = (void *) (&object->ptr_40);
  do
  {
    offset = offset + (-1);
    FUN_00122398(aux_ptr);
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 44);
  }
  while (offset != (-1));
  offset = 3;
  aux_ptr = (void *) (&object->ptr_c4);
  do
  {
    offset = offset + (-1);
    FUN_00122398(aux_ptr);
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 44);
  }
  while (offset != 0);
  offset = 3;
  aux_ptr = (void *) (&object->ptr_148);
  do
  {
    offset = offset + (-1);
    FUN_00122398(aux_ptr);
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 44);
  }
  while (offset != 0);
  object->u32_8 = value4;
  object->u32_c = value3;
  object->u32_10 = 0;
  object->u32_18 = 0;
  object->u32_1c = 0;
  object->u32_14 = 0;
  object->u32_20 = 0;
  object->u32_2c = 0;
  object->u32_24 = 0;
  object->u32_28 = 0;
  object->u32_30 = 0;
  object->u32_3c = 0;
  object->u32_34 = 0;
  object->u32_38 = 0;
  ((u32 (*)(void *, u32, u32, void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_40)->voidptr_8))))(&object->ptr_40, (u32) (__UINTPTR_TYPE__) gen_data_004d9cc0, 1, ((void *) object) + 0x30);
  ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_6c)->voidptr_8))))(&object->ptr_6c, (u32) (__UINTPTR_TYPE__) gen_data_004d9cc0, 1);
  ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_98)->voidptr_8))))(&object->ptr_98, (u32) (__UINTPTR_TYPE__) gen_data_004d9cc0, 1);
  ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_c4)->voidptr_8))))((Arg0Object_8aebe3 *) (object_bytes + 196), (u32) (__UINTPTR_TYPE__) gen_data_004d9ca8, 1);
  ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_f0)->voidptr_8))))((Arg0Object_8aebe3 *) (object_bytes + 240), (u32) (__UINTPTR_TYPE__) gen_data_004d9ca8, 1);
  ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_11c)->voidptr_8))))((Arg0Object_8aebe3 *) (object_bytes + 284), (u32) (__UINTPTR_TYPE__) gen_data_004d9ca8, 1);
  ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_148)->voidptr_8))))((Arg0Object_8aebe3 *) (object_bytes + 328), (u32) (__UINTPTR_TYPE__) gen_data_004d9c90, 1);
  ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0011cc68_1, object->ptr_174)->voidptr_8))))((Arg0Object_8aebe3 *) (object_bytes + 372), (u32) (__UINTPTR_TYPE__) gen_data_004d9c90, 1);
  ((u32 (*)(void *, u32, u32, void *)) ((__INTPTR_TYPE__) (*(GT_LOAD_FN(GenCode, *((GT_FNPTR32(GenCode) *) ((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1a0)) + 8))))))))((Arg0Object_8aebe3 *) (object_bytes + 416), (u32) (__UINTPTR_TYPE__) gen_data_004d9c78, 1, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x1a0)))) + 0x8))));
  object->u32_1cc = 5;
  return;
}
