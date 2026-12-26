/* GT PSP EBOOT 0x00113300 - leaf helper */
#include "p2r8_b04_00.h"
void p2r8_p2r8_b04_00_00113300(Arg0Object_8beddc *object, s32 value2)
{
  Frame_00113300 frame;
  void *aux_ptr;
  LocalView_p2r8_b04_00_00113300_ptr *object_ptr;
  void *cursor;
  void *scan_ptr;
  LocalView_p2r8_b04_00_00113300_ptr2 *item_ptr;
  s32 offset;
  s32 delta;
  void *walk_ptr;
  object->u8_19 = 1;
  object->s32_0 = 0;
  object->s32_4 = 0;
  object->s32_8 = 0;
  object->u8_18 = 0;
  frame.slot_38 = 0;
  GT_STORE_P(frame.slot_34 , 0);
  fn_str_vector_m_fill_insert_003d8338(object, 0, value2, &frame.slot_38);
  object_ptr = GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_34);
  if ((GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_34) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_34))[1], (void *) (cursor + (-1))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_00113300_1, GT_LOAD_P(Vtable_00113300_obj1, ((LocalView_p2r8_b04_00_00113300_obj1 *) GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_34))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_34));
    cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_00113300_1, GT_LOAD_P(Vtable_00113300_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  cursor = 0;
  if (0 < value2)
  {
    walk_ptr = GT_LOAD_P(void, object->voidptr_0);
    delta = 0;
    do
    {
      aux_ptr = FUN_0035e344(0x18);
      FUN_00112a50(aux_ptr);
      GT_STORE_P(frame.slot_3c , FUN_0035e344(0x10));
      offset = delta * 8;
      item_ptr = walk_ptr + offset;
      GT_STORE_P(GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_3c)->ptr_0 , (Vtable_00113300_ptr *) gen_tbl_004c1890);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_3c))[1], (void *) ((void *) 1));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_3c))[3], (void *) aux_ptr);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_3c))[2], (void *) ((void *) 1));
      FUN_0038a380(&frame.slot_3c, aux_ptr, aux_ptr);
      GT_STORE_P(item_ptr->ptr_0 , aux_ptr);
      object_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
      GT_STORE_P(item_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r8_b04_00_00113300_ptr, frame.slot_3c));
      GT_STORE_P(frame.slot_3c , object_ptr);
      if (object_ptr == 0)
      {
        label_1:
        walk_ptr = GT_LOAD_P(void, object->voidptr_0);

      }
      else
      {
        scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
        GT_STORE_P(object_ptr->ptr_4 , scan_ptr + (-1));
        if (scan_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_00113300_1, GT_LOAD_P(Vtable_00113300_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          scan_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
          GT_STORE_P(object_ptr->ptr_8 , scan_ptr + (-1));
          if (scan_ptr == ((void *) 1))
          {
            GT_LOAD_FN(Vcall_00113300_1, GT_LOAD_P(Vtable_00113300_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_1;
          }
          walk_ptr = GT_LOAD_P(void, object->voidptr_0);
        }
        else
        {
          walk_ptr = GT_LOAD_P(void, object->voidptr_0);
        }
      }
      delta = delta + 1;
      GT_STORE_P(*(GT_LOAD_P(GT_PTR32(void), *((GT_PTR32(GT_PTR32(void)) *) (walk_ptr + offset)))), cursor);
      walk_ptr = GT_LOAD_P(void, object->voidptr_0);
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + offset)));
    }
    while (value2 != delta);
  }
  GT_STORE_P(object->ptr_14 , cursor);
  GT_STORE_P(object->ptr_c , cursor);
  GT_STORE_P(object->ptr_10 , cursor);
  return;
}
