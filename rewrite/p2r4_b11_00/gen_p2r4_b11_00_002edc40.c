/* GT PSP EBOOT 0x002edc40 - leaf helper */
#include "p2r4_b11_00.h"
void gen_p2r4_b11_00_002edc40(Arg0Object_78e5e6 *value, u32 value2, u32 value3)
{
  LocalView_p2r4_b11_00_002edc40_tmp *object_ptr;
  LocalView_p2r4_b11_00_002edc40_ptr *item_ptr;
  u32 *aux_ptr;
  LocalView_p2r4_b11_00_002edc40_tmp2 *node_ptr;
  LocalView_p2r4_b11_00_002edc40_ptr3 *record_ptr;
  LocalView_p2r4_b11_00_002edc40_tmp3 *owner_ptr;
  s32 offset;
  LocalView_p2r4_b11_00_002edc40_tmp5 *target_ptr;
  s32 state;
  if ((value3 != 0) && ((state = value->s32_298, 0 < state)))
  {
    offset = 0;
    record_ptr = (void *) (&value->ptr_c);
    owner_ptr = (void *) (&value->s32_10);
    do
    {
      if ((value3 & owner_ptr->u32_10) != 0)
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_tmp, value->ptr_c);
        target_ptr = GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_tmp5, owner_ptr->ptr_8);
        if (node_ptr == 0)
        {
          node_ptr = FUN_7699_00331da0(0x88);
          GT_STORE_P(value->ptr_10 , (void *) ((void *) node_ptr));
          GT_STORE_P(value->ptr_c , (void *) node_ptr);
          GT_STORE_P(value->ptr_4 , node_ptr);
          value->u32_8 = value->u32_10;
          node_ptr->u32_80 = 0;
          node_ptr->u32_84 = 0;
          label_1:
          node_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);

        }
        else
        {
          if (GT_LOAD_P(void, value->voidptr_10) == (&node_ptr->u32_80))
          {
            object_ptr = FUN_7699_00331da0(0x88);
            object_ptr->u32_84 = 0;
            GT_STORE_P(node_ptr->ptr_84 , (void *) ((void *) object_ptr));
            GT_STORE_P(value->ptr_c , object_ptr);
            GT_STORE_P(object_ptr->ptr_80 , node_ptr);
            GT_STORE_P(value->ptr_10 , (void *) ((void *) object_ptr));
            goto label_1;
          }
          node_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
        }
        if (node_ptr != 0)
        {
          node_ptr->u32_4 = value2;
        }
        node_ptr = (LocalView_p2r4_b11_00_002edc40_tmp2 *) (((u8 *) GT_LOAD_P(void, value->voidptr_10)) + 8);
        GT_STORE_P(value->ptr_10 , (void *) ((void *) node_ptr));
        if (((void *) node_ptr) == ((LocalView_p2r4_b11_00_NestedView_002edc40_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_tmp2, record_ptr->ptr_0)) + 0x80)))
        {
          node_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_tmp2, record_ptr->ptr_0)->voidptr_84);
          if (node_ptr != 0)
          {
            GT_STORE_P(value->ptr_10 , (void *) ((void *) node_ptr));
            GT_STORE_P(record_ptr->ptr_0 , node_ptr);
            goto label_2;
          }
          node_ptr = GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_tmp2, value->ptr_14);
        }
        else
        {
          label_2:
          node_ptr = GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_tmp2, value->ptr_14);

        }
        GT_STORE_P(value->ptr_14 , ((void *) node_ptr) + 1);
        node_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
        aux_ptr = ((void *) node_ptr) + (-8);
        if (GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_tmp2, record_ptr->ptr_0) == node_ptr)
        {
          aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, node_ptr->voidptr_80)) + 0x78);
        }
        item_ptr = GT_LOAD_P(LocalView_p2r4_b11_00_002edc40_ptr, target_ptr->ptr_8);
        GT_STORE_P(target_ptr->ptr_8 , (void *) aux_ptr);
        if (item_ptr == 0)
        {
          GT_STORE_P(target_ptr->ptr_4 , aux_ptr);
        }
        else
        {
          GT_STORE_P(item_ptr->ptr_0 , aux_ptr);
        }
        *aux_ptr = 0;
        target_ptr->s32_c = target_ptr->s32_c + 1;
      }
      offset = offset + 1;
      owner_ptr = ((void *) owner_ptr) + 0x14;
    }
    while (state != offset);
  }
  return;
}
