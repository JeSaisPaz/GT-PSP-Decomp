/* GT PSP EBOOT 0x0025fde4 - leaf helper */
#include "g2m_b09.h"
void gen_g2m_b09_0025fde4(void)
{
  s32 offset;
  LocalView_g2m_b09_0025fde4_ptr *object_ptr;
  LocalView_g2m_b09_0025fde4_ptr2 *item_ptr;
  LocalView_g2m_b09_0025fde4_tmp2 *node_ptr;
  LocalView_g2m_b09_0025fde4_ptr3 *record_ptr;
  u32 state;
  void *cursor;
  u32 result;
  do
  {
    offset = GT_LOAD_FN(Vcall_0025fde4_1, GT_LOAD_P(Vtable_0025fde4_obj1, ((LocalView_g2m_b09_0025fde4_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, node_ptr->voidptr_28)) + (-4))))))->ptr_0)->ptr_8)(((LocalView_g2m_b09_0025fde4_obj1 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, node_ptr->voidptr_28)) + (-4)))))));
    if (offset == 0)
    {
      item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, record_ptr->voidptr_4)) + (-4)))));
      GT_LOAD_FN(Vcall_0025fde4_2, GT_LOAD_P(Vtable_0025fde4_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
      GT_LOAD_FN(Vcall_0025fde4_2, GT_LOAD_P(Vtable_0025fde4_ptr2, item_ptr->ptr_0)->ptr_4)(item_ptr);
      record_ptr->s32_4 = record_ptr->s32_4 + (-4);
      FUN_0025d584(node_ptr, ((void *) node_ptr) + 0x4c);
      FUN_00272aa0(&result);
      if ((((void *) node_ptr) + 0x4c) != (&result))
      {
        FUN_00257ad8(((void *) node_ptr) + 0x4c, result);
      }
      FUN_af41_002579ec(&result);
      offset = record_ptr->s32_4 - record_ptr->s32_0;
      goto label_1;
    }
    item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, record_ptr->voidptr_4)) + (-4)))));
    GT_LOAD_FN(Vcall_0025fde4_2, GT_LOAD_P(Vtable_0025fde4_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    GT_LOAD_FN(Vcall_0025fde4_2, GT_LOAD_P(Vtable_0025fde4_ptr2, item_ptr->ptr_0)->ptr_4)(item_ptr);
    offset = record_ptr->s32_4 + (-4);
    record_ptr->s32_4 = offset;
  }
  while (state < ((u32) ((offset - record_ptr->s32_0) >> 2)));
  offset = offset - record_ptr->s32_0;
  label_1:
  if (((u32) (offset >> 2)) <= state)
  {
    FUN_0025fef4();
    return;
  }

  FUN_0025d5d4((void *) node_ptr, 3);
  if (GT_LOAD_P(void, node_ptr->voidptr_54) == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_0025fde4_ptr, node_ptr->ptr_38);
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_0025fde4_1, GT_LOAD_P(Vtable_0025fde4_obj2, ((LocalView_g2m_b09_0025fde4_obj2 *) GT_LOAD_P(void, node_ptr->voidptr_54))->ptr_0)->ptr_18)(((LocalView_g2m_b09_0025fde4_obj2 *) GT_LOAD_P(void, node_ptr->voidptr_54)));
    if (offset != 0)
    {
      FUN_0025d5d4((void *) node_ptr, 3);
      FUN_0025fef4();
      return;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_0025fde4_ptr, node_ptr->ptr_38);
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_0025fde4_ptr2, object_ptr->ptr_0);
  if ((((u32) item_ptr->s32_4) >> 8) != 0)
  {
    node_ptr->u32_18 = ((u32) item_ptr->s32_4) >> 8;
  }
  if ((gen_data_004fb20c != '\0') && (node_ptr->s8_58 == '\0'))
  {
    node_ptr->u8_58 = 1;
  }
  GT_STORE_P(node_ptr->ptr_38 , (void *) (((void *) object_ptr) + 4));
  GT_LOAD_FN(Vcall_0025fde4_2, GT_LOAD_P(Vtable_0025fde4_ptr2, item_ptr->ptr_0)->ptr_14)(item_ptr);
  ((u32 (*)(void)) ((__INTPTR_TYPE__) (*(GT_LOAD_FN(GenCode, *((GT_FNPTR32(GenCode) *) (((node_ptr->s32_50 * 4) + cursor) + (-0x4d88))))))))();
  return;
}
