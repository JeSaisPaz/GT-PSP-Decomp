/* GT PSP EBOOT 0x0015eac0 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_0015eac0(Arg0Object_b8475d *object, u32 value2, Arg2Object_c58012 *object3)
{
  Frame_0015eac0 frame;
  void *aux_ptr;
  LocalView_p2r9g_b05_00_0015eac0_ptr *object_ptr;
  s32 *temp_ptr;
  void *cursor;
  void *scan_ptr;
  LocalView_p2r9g_b05_00_0015eac0_ptr3 *item_ptr;
  LocalView_p2r9g_b05_00_0015eac0_ptr4 *node_ptr;
  s32 state;
  void *walk_ptr;
  LocalView_p2r9g_b05_00_NestedView_0015eac0_1 *offset_ptr;
  void *position_ptr;
  node_ptr = (void *) (&object->u32_4);
  position_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
  state = object3->s32_4;
  object->u32_0 = 0;
  object->u32_4 = 0;
  object->u32_8 = 0;
  object->u32_c = 0;
  if (position_ptr != 0)
  {
    aux_ptr = (void *) FUN_0015e4ec(value2);
    FUN_003e076c(&frame.slot_30, aux_ptr, position_ptr, 0x80);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_2c);
    object->u32_0 = frame.slot_30;
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_2c)) != GT_LOAD_P(void, object->voidptr_4))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_2c) == 0)
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, node_ptr->ptr_0);
      }
      else
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_2c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_2c))[1] + 1;
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, node_ptr->ptr_0);
      }
      if (item_ptr == 0)
      {
        label_1:
        GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);

      }
      else
      {
        scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
        GT_STORE_P(item_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_8)(item_ptr, 0);
          scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
          GT_STORE_P(item_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr, 0);
            goto label_1;
          }
          GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_2c));
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_2c);
    }
    if ((object_ptr != 0) && ((scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr3, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (scan_ptr + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_0015eac0_1, GT_LOAD_P(Vtable_0015eac0_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0015eac0_1, GT_LOAD_P(Vtable_0015eac0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      }
    }
  }
  if (state == 0)
  {
    return;
  }
  object_ptr = (void *) FUN_0015e4f4(value2);
  if (object_ptr->s32_0 == 0)
  {
    frame.slot_40 = 0;
    GT_STORE_P(frame.slot_3c , 0);
    label_2:
    position_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);

  }
  else
  {
    position_ptr = (void *) FUN_0015e5e0((void *) ((__INTPTR_TYPE__) object_ptr->s32_0), state, 0x80);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr3, object_ptr->ptr_4);
    walk_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    if (item_ptr != 0)
    {
      GT_STORE_P(item_ptr->ptr_4 , (void *) (GT_LOAD_P(void, item_ptr->voidptr_4) + 1));
      temp_ptr = (void *) (&item_ptr->s32_4);
      *temp_ptr = (*temp_ptr) + 1;
      *temp_ptr = (*temp_ptr) + 1;
    }
    frame.slot_40 = (s32) ((__INTPTR_TYPE__) position_ptr);
    GT_STORE_P(frame.slot_3c , (void *) FUN_0035e344(0x18));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c)->ptr_0 , (Vtable_0015eac0_ptr *) gen_tbl_004befa8);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))[3], (void *) position_ptr);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))[4], (void *) walk_ptr);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))[5], (void *) ((void *) item_ptr));
    if (item_ptr != 0)
    {
      item_ptr->s32_4 = item_ptr->s32_4 + 1;
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
      GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_8)(item_ptr, 0);
        cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
        GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr, 0);
        }
      }
    }
    if (GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c) == 0)
    {
      FUN_0015e64c(walk_ptr, position_ptr);
    }
    if ((item_ptr != 0) && ((walk_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (walk_ptr + (-1))), walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_8)(item_ptr, position_ptr);
      walk_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (walk_ptr + (-1)));
      if (walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr, position_ptr);
      }
    }
    FUN_0038a380(&frame.slot_3c, position_ptr, position_ptr);
    if (item_ptr == 0)
    {
      position_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }
    else
    {
      scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
      GT_STORE_P(item_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_8)(item_ptr, 0);
        scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
        GT_STORE_P(item_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr, 0);
          goto label_2;
        }
        position_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      }
      else
      {
        position_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      }
    }
  }
  walk_ptr = position_ptr + 8;
  if (position_ptr == 0)
  {
    walk_ptr = 0;
  }
  FUN_003e049c(&frame.slot_38, &frame.slot_40, state, walk_ptr);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c);
  if ((GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c) != 0) && ((offset_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))[1], (void *) ((void *) (((void *) offset_ptr) + (-1)))), offset_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_0015eac0_1, GT_LOAD_P(Vtable_0015eac0_obj1, ((LocalView_p2r9g_b05_00_0015eac0_obj1 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_3c));
    scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
    if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_0015eac0_1, GT_LOAD_P(Vtable_0015eac0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_34);
  node_ptr = (void *) (&object->u32_c);
  object->u32_8 = frame.slot_38;
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_34)) == GT_LOAD_P(void, object->voidptr_c))
    goto label_3;
  if (GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_34) == 0)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, node_ptr->ptr_0);
  }
  else
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_34))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_34))[1] + 1;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, node_ptr->ptr_0);
  }
  if (item_ptr == 0)
  {
    label_4:
    GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);

  }
  else
  {
    scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
    GT_STORE_P(item_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
    if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_8)(item_ptr, 0);
      scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0015eac0_2, GT_LOAD_P(Vtable_0015eac0_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr, 0);
        goto label_4;
      }
      GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);
    }
    else
    {
      GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_34));
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr, frame.slot_34);
  label_3:
  if ((object_ptr != 0) && ((scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0015eac0_ptr3, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (scan_ptr + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_0015eac0_1, GT_LOAD_P(Vtable_0015eac0_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
    if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_0015eac0_1, GT_LOAD_P(Vtable_0015eac0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }

  return;
}
