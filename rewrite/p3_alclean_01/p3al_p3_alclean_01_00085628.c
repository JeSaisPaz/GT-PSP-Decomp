/* GT PSP EBOOT 0x00085628 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00085628(Arg0Object_b60803 *value, Arg1Object_339e38 *value2, void *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  Frame_00085628 frame;
  u32 offset;
  u32 delta;
  LocalView_p3_alclean_01_00085628_ptr *object_ptr;
  u32 word;
  LocalView_p3_alclean_01_00085628_tmp4 *item_ptr;
  LocalView_p3_alclean_01_00085628_ptr2 *node_ptr;
  LocalView_p3_alclean_01_00085628_ptr3 *record_ptr;
  LocalView_p3_alclean_01_00085628_ptr4 *owner_ptr;
  LocalView_p3_alclean_01_00085628_ptr5 *target_ptr;
  FUN_00085244(value, value2, object3, value4, value5, value6, fvalue7, fvalue8);
  if (value2->s32_10 != 0)
  {
    FUN_00317eec(((void *) value) + 0x40, *((u32 *) (((u8 *) value2) + 0x10)));
    item_ptr = (LocalView_p3_alclean_01_00085628_tmp4 *) (((u8 *) (((void *) value) + (value->s32_44 * 0xc))) + 0x10);
    FUN_00318324(((void *) value) + 0x40, *((u32 *) (((u8 *) value) + 0x44)));
    offset = FUN_000844d4(value);
    target_ptr = (void *) (&item_ptr->s32_c);
    frame.slot_40 = 0;
    GT_STORE_P(frame.slot_3c , 0);
    delta = (item_ptr->s32_10 - item_ptr->s32_c) >> 3;
    if (offset < delta)
    {
      FUN_003a5710(target_ptr, (void *) (((u8 *) GT_LOAD_P(void, item_ptr->voidptr_c)) + (offset * 8)), GT_LOAD_P(void, item_ptr->voidptr_10));
    }
    else
    {
      fn_str_vector_m_fill_insert_003a5db8(target_ptr, item_ptr->u32_10, offset - delta, &frame.slot_40);
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, frame.slot_3c);
    if ((GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, frame.slot_3c) != 0) && ((item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, frame.slot_3c))[1], (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) 1))))
    {
      GT_LOAD_FN(Vcall_00085628_1, GT_LOAD_P(Vtable_00085628_obj1, ((LocalView_p3_alclean_01_00085628_obj1 *) GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, frame.slot_3c));
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
      if (item_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_00085628_1, GT_LOAD_P(Vtable_00085628_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
      }
    }
    if (0 < ((s32) offset))
    {
      delta = 0;
      do
      {
        object_ptr = FUN_000844c4(value, delta);
        node_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085628_ptr2, object_ptr->ptr_4);
        word = object_ptr->u32_0;
        if (node_ptr != 0)
        {
          GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
        }
        object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_01_00085628_ptr, target_ptr->ptr_0)) + (delta * 8));
        object_ptr->u32_0 = word;
        owner_ptr = (LocalView_p3_alclean_01_00085628_ptr4 *) (((u8 *) object_ptr) + 4);
        if (node_ptr != GT_LOAD_P(LocalView_p3_alclean_01_00085628_ptr2, object_ptr->ptr_4))
        {
          if (node_ptr == 0)
          {
            record_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00085628_ptr2, owner_ptr->ptr_0);
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
            record_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00085628_ptr2, owner_ptr->ptr_0);
          }
          if (record_ptr == 0)
          {
            label_1:
            GT_STORE_P(owner_ptr->ptr_0 , node_ptr);

          }
          else
          {
            item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (LocalView_p3_alclean_01_00085628_tmp4 *) (((u8 *) item_ptr) + (-1)));
            if (item_ptr == ((void *) 1))
            {
              GT_LOAD_FN(Vcall_00085628_1, GT_LOAD_P(Vtable_00085628_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
              item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (LocalView_p3_alclean_01_00085628_tmp4 *) (((u8 *) item_ptr) + (-1)));
              if (item_ptr == ((void *) 1))
              {
                GT_LOAD_FN(Vcall_00085628_1, GT_LOAD_P(Vtable_00085628_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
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
        if ((node_ptr != 0) && ((item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p3_alclean_01_00085628_tmp4 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) 1))))
        {
          GT_LOAD_FN(Vcall_00085628_1, GT_LOAD_P(Vtable_00085628_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
          item_ptr = GT_LOAD_P(LocalView_p3_alclean_01_00085628_tmp4, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (LocalView_p3_alclean_01_00085628_tmp4 *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) 1))
          {
            GT_LOAD_FN(Vcall_00085628_1, GT_LOAD_P(Vtable_00085628_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
          }
        }
        delta = delta + 1;
      }
      while (offset != delta);
    }
  }
  return;
}
