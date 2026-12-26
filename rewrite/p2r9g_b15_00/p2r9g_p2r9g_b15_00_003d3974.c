/* GT PSP EBOOT 0x003d3974 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d3974(Arg0Object_44e0f3 *object)
{
  Frame_003d3974 frame;
  LocalView_p2r9g_b15_00_003d3974_ptr *object_ptr;
  void *aux_ptr;
  void *cursor;
  void *scan_ptr;
  LocalView_p2r9g_b15_00_003d3974_ptr2 *item_ptr;
  LocalView_p2r9g_b15_00_003d3974_ptr3 *node_ptr;
  LocalView_p2r9g_b15_00_003d3974_ptr4 *record_ptr;
  void *temp_ptr;
  u8 *call_ptr;
  void *data_ptr;
  FUN_003d3468(frame.slot_40, object);
  GT_LOAD_FN(Vcall_003d3974_2, GT_LOAD_P(Vtable_003d3974_object, object->ptr_0)->ptr_c)(object, 0);
  if (object->s32_4 == 0)
  {
    object->s32_4 = 0x6a;
    FUN_002bc764(object, 0, object->s32_54, 1, object->s32_64, frame.slot_40);
    goto label_1;
  }
  if (object->s32_4 != 0x6a)
  {
    goto label_1;
  }
  if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d3974_1, object->ptr_8)->s32_a8 == 0)
  {
    item_ptr = ((void *) object) + 0x78;
    object->s32_6c = GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d3974_1, object->ptr_8)->s32_b8;
    scan_ptr = (void *) FUN_002bc3e0(object, item_ptr, 0xc4, 0);
    if (scan_ptr == 0)
      goto label_1;
    GT_STORE_P(object->ptr_70 , (void *) GT_LOAD_P(u8, object->ptr_e4));
    if (GT_LOAD_P(u8, object->ptr_e4) == 0)
    {
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_6c);
      GT_STORE_P(object->ptr_70 , (void *) scan_ptr);
    }
    else
    {
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_6c);
    }
    GT_STORE_P(object->ptr_74 , (u8 *) ((__INTPTR_TYPE__) (((u8 *) scan_ptr) - GT_LOAD_P(u8, object->ptr_70))));
    object_ptr = (void *) FUN_91c7_0015e4ec(((void *) object) + 0x44);
    scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    call_ptr = (void *) GT_LOAD_P(u8, object->ptr_70);
    if (scan_ptr == 0)
    {
      frame.slot_48 = 0;
      GT_STORE_P(frame.slot_44 , 0);
    }
    else
    {
      FUN_1eba_00330888((void *) (((u8 *) scan_ptr) + 0x6c));
      temp_ptr = (void *) FUN_a51b_00328b18((void *) (((u8 *) scan_ptr) + 8), call_ptr, 0x80);
      FUN_b73d_00330b24((void *) (((u8 *) scan_ptr) + 0x6c));
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr3, object_ptr->ptr_4);
      scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      if (node_ptr != 0)
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
        object_ptr = (void *) (&node_ptr->ptr_4);
        object_ptr->s32_0 = object_ptr->s32_0 + 1;
        object_ptr->s32_0 = object_ptr->s32_0 + 1;
      }
      frame.slot_48 = (s32) ((__INTPTR_TYPE__) temp_ptr);
      GT_STORE_P(frame.slot_44 , (void *) FUN_0035e344(0x18));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44)->ptr_0 , (Vtable_003d3974_ptr *) gen_tbl_004bef90);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[3], (void *) temp_ptr);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[4], (void *) scan_ptr);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[5], (void *) ((void *) node_ptr));
      if (node_ptr != 0)
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, node_ptr->ptr_4);
        GT_STORE_P(node_ptr->ptr_4 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d3974_3, GT_LOAD_P(Vtable_003d3974_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
          cursor = (void *) GT_LOAD_P(u8, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d3974_3, GT_LOAD_P(Vtable_003d3974_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
          }
        }
      }
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44) == 0)
      {
        FUN_003b93b4(scan_ptr, temp_ptr);
      }
      if ((node_ptr != 0) && ((scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (void *) (((u8 *) scan_ptr) + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003d3974_3, GT_LOAD_P(Vtable_003d3974_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr, temp_ptr);
        scan_ptr = (void *) GT_LOAD_P(u8, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (void *) (((u8 *) scan_ptr) + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d3974_3, GT_LOAD_P(Vtable_003d3974_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, temp_ptr);
        }
      }
      FUN_0038a380(&frame.slot_44, temp_ptr, temp_ptr);
      if ((node_ptr != 0) && ((scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (void *) (((u8 *) scan_ptr) + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003d3974_3, GT_LOAD_P(Vtable_003d3974_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
        scan_ptr = (void *) GT_LOAD_P(u8, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (void *) (((u8 *) scan_ptr) + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d3974_3, GT_LOAD_P(Vtable_003d3974_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
        }
      }
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44);
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[1] + 1;
    }
    object->s32_13c = frame.slot_48;
    node_ptr = (void *) (&object->ptr_140);
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr3, object->ptr_140)))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44) == 0)
      {
        record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      else
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[1] + 1;
        record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      if (record_ptr == 0)
      {
        label_2:
        GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d3974_ptr3 *) object_ptr);

      }
      else
      {
        scan_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr4, record_ptr->ptr_0)->ptr_8)(record_ptr);
          scan_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
            goto label_2;
          }
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d3974_ptr3 *) object_ptr);
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d3974_ptr3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44));
        }
      }
    }
    if ((object_ptr != 0) && ((scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr3, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (scan_ptr + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      scan_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
      GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      }
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44);
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44) == 0)
    {
      label_3:
      scan_ptr = (void *) GT_LOAD_P(u8, object->ptr_74);

    }
    else
    {
      scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[1]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))[1], (void *) ((void *) ((void *) (scan_ptr + (-1)))));
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_obj1, ((LocalView_p2r9g_b15_00_003d3974_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_44));
        scan_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_3;
        }
        scan_ptr = (void *) GT_LOAD_P(u8, object->ptr_74);
      }
      else
      {
        scan_ptr = (void *) GT_LOAD_P(u8, object->ptr_74);
      }
    }
    if (scan_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_13c);
    }
    else
    {
      aux_ptr = (void *) FUN_0015e4f4(((void *) object) + 0x44);
      FUN_003d35b4(&frame.slot_50, aux_ptr, GT_LOAD_P(u8, object->ptr_74), 0x80);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_4c);
      node_ptr = (void *) (&object->ptr_148);
      object->s32_144 = frame.slot_50;
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_4c)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr3, object->ptr_148)))
      {
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_4c) == 0)
        {
          record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_4c))[1] + 1;
          record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        if (record_ptr == 0)
        {
          label_4:
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d3974_ptr3 *) ((void *) object_ptr));

        }
        else
        {
          scan_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_4);
          GT_STORE_P(record_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr4, record_ptr->ptr_0)->ptr_8)(record_ptr);
            scan_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
            if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
              goto label_4;
            }
            GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d3974_ptr3 *) ((void *) object_ptr));
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d3974_ptr3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_4c));
          }
        }
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr, frame.slot_4c);
      }
      if (object_ptr == 0)
      {
        label_5:
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_13c);

      }
      else
      {
        scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_ptr3, object_ptr->ptr_4);
        GT_STORE_P(object_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          scan_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_5;
          }
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_13c);
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_13c);
        }
      }
    }
    do
    {
      scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
      temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      data_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
      object_ptr->s32_0 = item_ptr->s32_0;
      item_ptr = ((void *) item_ptr) + 16;
      node_ptr = ((void *) object_ptr) + 16;
      GT_STORE_P(object_ptr->ptr_4 , (void *) scan_ptr);
      GT_STORE_P(object_ptr->ptr_8 , (void *) temp_ptr);
      GT_STORE_P(object_ptr->ptr_c , (void *) data_ptr);
      object_ptr = (void *) node_ptr;
    }
    while (((void *) item_ptr) != (((Arg0Object_44e0f3 *) ((void *) object + 0x138))));
    node_ptr->s32_0 = item_ptr->s32_0;
    scan_ptr = (void *) FUN_a59f_002bc3e0(object, object->s32_13c + 0xc4, GT_LOAD_P(u8, object->ptr_70) + (-0xc4), 0);
    if (scan_ptr == 0)
    {
      goto label_1;
    }
    if ((GT_LOAD_P(u8, object->ptr_74) != 0) && ((scan_ptr = (void *) FUN_a59f_002bc3e0(object, object->s32_144, GT_LOAD_P(u8, object->ptr_74), 1), scan_ptr == 0)))
    {
      goto label_1;
    }
    FUN_002bc618(object);
    if (object->s32_68 == 0)
    {
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_40);
    }
    else
    {
      scan_ptr = (void *) FUN_00106e00(GT_LOAD_P(void, object->voidptr_68), object->s32_13c, GT_LOAD_P(u8, object->ptr_70), object->s32_144, GT_LOAD_P(u8, object->ptr_74));
      if (scan_ptr == 0)
        goto label_1;
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_40);
    }
    FUN_00105fc8(scan_ptr, ((Arg0Object_44e0f3 *) ((void *) object + 0x13c)), ((Arg0Object_44e0f3 *) ((void *) object + 0x144)));
  }
  label_1:
  if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c) != 0) && ((scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c))[1], (void *) ((void *) ((void *) (scan_ptr + (-1))))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_obj2, ((LocalView_p2r9g_b15_00_003d3974_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c));
    scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c))[2], (void *) ((void *) ((void *) (scan_ptr + (-1)))));
    if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003d3974_1, GT_LOAD_P(Vtable_003d3974_obj2, ((LocalView_p2r9g_b15_00_003d3974_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d3974_obj2, frame.slot_3c));
    }
  }

  return;
}
