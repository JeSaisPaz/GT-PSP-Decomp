/* GT PSP EBOOT 0x00083f14 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00083f14(Arg0Object_9f416e *value, Arg1Object_339e38 *value2, void *object3)
{
  (void) object3;
  Frame_00083f14 frame;
  u32 offset;
  u32 delta;
  LocalView_p3_alclean_01_00083f14_ptr *object_ptr;
  u32 word;
  LocalView_p3_alclean_01_00083f14_tmp4 *item_ptr;
  LocalView_p3_alclean_01_00083f14_ptr2 *node_ptr;
  LocalView_p3_alclean_01_00083f14_ptr3 *record_ptr;
  LocalView_p3_alclean_01_00083f14_ptr4 *owner_ptr;
  LocalView_p3_alclean_01_00083f14_ptr5 *target_ptr;
  thunk_FUN_000837dc(value, value2, object3);
  if (value2->s32_10 != 0)
  {
    FUN_00317eec(((void *) value) + 0x4c, *((u32 *) (((u8 *) value2) + 0x10)));
    item_ptr = (LocalView_p3_alclean_01_00083f14_tmp4 *) (((u8 *) (((void *) value) + (value->s32_50 * 0xc))) + 0x20);
    FUN_00318324(((void *) value) + 0x4c, *((u32 *) (((u8 *) value) + 0x50)));
    offset = FUN_000830a4(value);
    target_ptr = (void *) (&item_ptr->s32_8);
    frame.slot_40 = 0;
    GT_STORE_P(frame.slot_3c , 0);
    delta = (item_ptr->s32_c - item_ptr->s32_8) >> 3;
    if (offset < delta)
    {
      FUN_003a3d2c(target_ptr, (void *) (((u8 *) GT_LOAD_P(void, item_ptr->voidptr_8)) + (offset * 8)), GT_LOAD_P(void, item_ptr->voidptr_c));
    }
    else
    {
      fn_str_vector_m_fill_insert_003a46f4(target_ptr, item_ptr->u32_c, offset - delta, &frame.slot_40);
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, frame.slot_3c);
    if ((GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, frame.slot_3c) != 0) && ((item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, frame.slot_3c))[1], (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) 1))))
    {
      GT_LOAD_FN(Vcall_00083f14_1, GT_LOAD_P(Vtable_00083f14_obj1, ((LocalView_p3_alclean_01_00083f14_obj1 *) GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, frame.slot_3c));
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
      if (item_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_00083f14_1, GT_LOAD_P(Vtable_00083f14_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
      }
    }
    if (0 < ((s32) offset))
    {
      delta = 0;
      do
      {
        object_ptr = FUN_00083094(value, delta);
        node_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00083f14_ptr2, object_ptr->ptr_4);
        word = object_ptr->u32_0;
        if (node_ptr != 0)
        {
          GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
        }
        object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_01_00083f14_ptr, target_ptr->ptr_0)) + (delta * 8));
        object_ptr->u32_0 = word;
        owner_ptr = (LocalView_p3_alclean_01_00083f14_ptr4 *) (((u8 *) object_ptr) + 4);
        if (node_ptr != GT_LOAD_P(LocalView_p3_alclean_01_00083f14_ptr2, object_ptr->ptr_4))
        {
          if (node_ptr == 0)
          {
            record_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00083f14_ptr2, owner_ptr->ptr_0);
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
            record_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00083f14_ptr2, owner_ptr->ptr_0);
          }
          if (record_ptr == 0)
          {
            label_1:
            GT_STORE_P(owner_ptr->ptr_0 , node_ptr);

          }
          else
          {
            item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (LocalView_p3_alclean_01_00083f14_tmp4 *) (((u8 *) item_ptr) + (-1)));
            if (item_ptr == ((void *) 1))
            {
              GT_LOAD_FN(Vcall_00083f14_1, GT_LOAD_P(Vtable_00083f14_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
              item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (LocalView_p3_alclean_01_00083f14_tmp4 *) (((u8 *) item_ptr) + (-1)));
              if (item_ptr == ((void *) 1))
              {
                GT_LOAD_FN(Vcall_00083f14_1, GT_LOAD_P(Vtable_00083f14_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
                goto label_1;
              }
              GT_STORE_P(owner_ptr->ptr_0 , node_ptr);
            }
            else
            {
              GT_STORE_P(owner_ptr->ptr_0 , node_ptr);
            }
          }
        }
        if ((node_ptr != 0) && ((item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p3_alclean_01_00083f14_tmp4 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) 1))))
        {
          GT_LOAD_FN(Vcall_00083f14_1, GT_LOAD_P(Vtable_00083f14_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
          item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00083f14_tmp4, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (LocalView_p3_alclean_01_00083f14_tmp4 *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) 1))
          {
            GT_LOAD_FN(Vcall_00083f14_1, GT_LOAD_P(Vtable_00083f14_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
          }
        }
        delta = delta + 1;
      }
      while (offset != delta);
    }
  }
  return;
}
