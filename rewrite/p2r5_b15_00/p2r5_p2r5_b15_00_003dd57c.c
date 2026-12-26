/* GT PSP EBOOT 0x003dd57c - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003dd57c(Arg0Object_9986d2 *value, Arg1Object_41198a *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  LocalView_p2r5_b15_00_003dd57c_tmp *object_ptr;
  s32 offset;
  LocalView_p2r5_b15_00_003dd57c_ptr *item_ptr;
  LocalView_p2r5_b15_00_003dd57c_ptr2 *node_ptr;
  if (object2 == 0)
  {
    item_ptr = GT_LOAD_P(void, value->voidptr_2c);
    value->u32_28 = 0;
    value->u32_2c = 0;
    if ((item_ptr != 0) && ((object_ptr = GT_LOAD_P(LocalView_p2r5_b15_00_003dd57c_tmp, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1)), object_ptr == ((void *) 1))))
    {
      GT_LOAD_FN(Vcall_003dd57c_1, GT_LOAD_P(Vtable_003dd57c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
      object_ptr = GT_LOAD_P(LocalView_p2r5_b15_00_003dd57c_tmp, item_ptr->ptr_8);
      GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003dd57c_1, GT_LOAD_P(Vtable_003dd57c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
        return;
      }
    }
  }
  else
  {
    value->u32_28 = object2->u32_0;
    object_ptr = GT_LOAD_P(LocalView_p2r5_b15_00_003dd57c_tmp, object2->ptr_4);
    item_ptr = (void *) (&value->u32_2c);
    if (((void *) object_ptr) != GT_LOAD_P(void, value->voidptr_2c))
    {
      if (object_ptr == 0)
      {
        node_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
      }
      else
      {
        object_ptr->s32_4 = object_ptr->s32_4 + 1;
        node_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
      }
      if (node_ptr != 0)
      {
        offset = node_ptr->s32_4;
        node_ptr->s32_4 = offset + (-1);
        if (offset != 1)
        {
          GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
          return;
        }
        GT_LOAD_FN(Vcall_003dd57c_1, GT_LOAD_P(Vtable_003dd57c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
        offset = node_ptr->s32_8;
        node_ptr->s32_8 = offset + (-1);
        if (offset != 1)
        {
          GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
          return;
        }
        GT_LOAD_FN(Vcall_003dd57c_1, GT_LOAD_P(Vtable_003dd57c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
      GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
    }
  }
  return;
}
