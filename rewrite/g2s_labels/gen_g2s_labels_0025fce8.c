/* GT PSP EBOOT 0x0025fce8 - leaf helper */
#include "g2s_labels.h"
void gen_g2s_labels_0025fce8(u32 value1, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value1;
  s32 state;
  LocalView_g2s_labels_0025fce8_ptr *object_ptr;
  LocalView_g2s_labels_0025fce8_ptr2 *item_ptr;
  LocalView_g2s_labels_0025fce8_tmp2 *node_ptr;
  void *cursor;
  if (GT_LOAD_P(void, node_ptr->voidptr_54) == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2s_labels_0025fce8_ptr, node_ptr->ptr_38);
  }
  else
  {
    state = GT_LOAD_FN(Vcall_0025fce8_1, GT_LOAD_P(Vtable_0025fce8_obj1, ((LocalView_g2s_labels_0025fce8_obj1 *) GT_LOAD_P(void, node_ptr->voidptr_54))->ptr_0)->ptr_18)(0, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
    if (state != 0)
    {
      FUN_0025d5d4();
      FUN_0025fef4();
      return;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2s_labels_0025fce8_ptr, node_ptr->ptr_38);
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_g2s_labels_0025fce8_ptr2, object_ptr->ptr_0);
  if ((((u32) item_ptr->s32_4) >> 8) != 0)
  {
    node_ptr->u32_18 = ((u32) item_ptr->s32_4) >> 8;
  }
  if ((gen_u8_004fb20c != '\0') && (node_ptr->s8_58 == '\0'))
  {
    node_ptr->u8_58 = 1;
  }
  GT_STORE_P(node_ptr->ptr_38 , (void *) (((void *) object_ptr) + 4));
  GT_LOAD_FN(Vcall_0025fce8_2, GT_LOAD_P(Vtable_0025fce8_ptr2, item_ptr->ptr_0)->ptr_14)(item_ptr);
  ((u32 (*)(void)) ((__INTPTR_TYPE__) (*(GT_LOAD_FN(GenCode, *((GT_FNPTR32(GenCode) *) (((node_ptr->s32_50 * 4) + cursor) + (-0x4d88))))))))();
  return;
}
