/* GT PSP EBOOT 0x003d4780 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d4780(Arg0Object_2ea18a *object)
{
  Frame_003d4780 frame;
  s8 state;
  LocalView_p2r9g_b15_00_003d4780_ptr *object_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b15_00_003d4780_tmp2 *item_ptr;
  void *cursor;
  LocalView_p2r9g_b15_00_003d4780_ptr2 *node_ptr;
  LocalView_p2r9g_b15_00_003d4780_ptr3 *record_ptr;
  LocalView_p2r9g_b15_00_003d4780_ptr4 *owner_ptr;
  void *scan_ptr;
  void *temp_ptr;
  FUN_003d3828(frame.slot_5c, object);
  GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_object, object->ptr_0)->ptr_c)(object, 0);
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (item_ptr == ((void *) ((__INTPTR_TYPE__) 0xf5)))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d4780_1, object->ptr_8)->s32_a8 == 0)
    {
      node_ptr = ((void *) object) + 0x7c;
      object->s32_70 = GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d4780_1, object->ptr_8)->s32_b8;
      item_ptr = (void *) FUN_002bc3e0(object, node_ptr, 0xc4, 0);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
      if (item_ptr == 0)
        goto label_1;
      GT_STORE_P(object->ptr_74 , (void *) GT_LOAD_P(u8, object->ptr_e8));
      if (GT_LOAD_P(u8, object->ptr_e8) == 0)
      {
        item_ptr = (void *) GT_LOAD_P(void, object->voidptr_70);
        GT_STORE_P(object->ptr_74 , (void *) item_ptr);
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(void, object->voidptr_70);
      }
      GT_STORE_P(object->ptr_78 , (LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) ((u8 *) item_ptr)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_74)))));
      object_ptr = (void *) FUN_91c7_0015e4ec(((void *) object) + 0x44);
      item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_74);
      if (item_ptr == 0)
      {
        frame.slot_74 = 0;
        GT_STORE_P(frame.slot_70 , 0);
      }
      else
      {
        FUN_1eba_00330888(((void *) item_ptr) + 0x6c);
        scan_ptr = (void *) FUN_a51b_00328b18(((void *) item_ptr) + 8, scan_ptr, 0x80);
        FUN_00330b24(((void *) item_ptr) + 0x6c);
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4);
        item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        if (record_ptr != 0)
        {
          GT_STORE_P(record_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, record_ptr->ptr_4) + 1));
          object_ptr = (void *) (&record_ptr->ptr_4);
          object_ptr->s32_0 = object_ptr->s32_0 + 1;
          object_ptr->s32_0 = object_ptr->s32_0 + 1;
        }
        frame.slot_74 = (s32) ((__INTPTR_TYPE__) scan_ptr);
        GT_STORE_P(frame.slot_70 , (void *) FUN_0035e344(0x18));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70)->ptr_0 , (void *) gen_tbl_004bef90);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[3], (void *) scan_ptr);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[4], (void *) ((void *) item_ptr));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[5], (void *) ((void *) record_ptr));
        if (record_ptr != 0)
        {
          GT_STORE_P(record_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, record_ptr->ptr_4) + 1));
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_4);
          GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
            }
          }
        }
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70) == 0)
        {
          FUN_003b93b4(item_ptr, scan_ptr);
        }
        if ((record_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003d4780_tmp2 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, scan_ptr);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003d4780_tmp2 *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, scan_ptr);
          }
        }
        FUN_0038a380(&frame.slot_70, scan_ptr, scan_ptr);
        if ((record_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003d4780_tmp2 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003d4780_tmp2 *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
          }
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70);
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[1] + 1;
      }
      object->s32_148 = frame.slot_74;
      record_ptr = (LocalView_p2r9g_b15_00_003d4780_ptr3 *) (((u8 *) object) + 332);
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70) != GT_LOAD_P(void, object->voidptr_14c))
      {
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70) == 0)
        {
          owner_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[1] + 1;
          owner_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
        }
        if (owner_ptr == 0)
        {
          label_2:
          GT_STORE_P(record_ptr->ptr_0 , (Vtable_003d4780_ptr3 *) object_ptr);

        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, owner_ptr->ptr_4);
          GT_STORE_P(owner_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003d4780_tmp2 *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, owner_ptr->ptr_8);
            GT_STORE_P(owner_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003d4780_tmp2 *) (((u8 *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
              goto label_2;
            }
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003d4780_ptr3 *) ((void *) object_ptr));
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003d4780_ptr3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70));
          }
        }
      }
      if ((object_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70);
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70) == 0)
      {
        label_3:
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_78);

      }
      else
      {
        item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[1]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1)))));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_obj1, ((LocalView_p2r9g_b15_00_003d4780_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_70));
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_3;
          }
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_78);
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_78);
        }
      }
      if (item_ptr == 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_148);
      }
      else
      {
        aux_ptr = (void *) FUN_0015e4f4(((Arg0Object_2ea18a *) ((void *) object + 0x44)));
        FUN_003d35b4(&frame.slot_7c, aux_ptr, GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_78), 0x80);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_78);
        object->s32_150 = frame.slot_7c;
        record_ptr = (void *) (((Arg0Object_2ea18a *) ((void *) object + 0x154)));
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_78) != GT_LOAD_P(void, object->voidptr_154))
        {
          if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_78) == 0)
          {
            owner_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          }
          else
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_78))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_78))[1] + 1;
            owner_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          }
          if (owner_ptr == 0)
          {
            label_4:
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003d4780_ptr3 *) ((void *) object_ptr));

          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, owner_ptr->ptr_4);
            GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, owner_ptr->ptr_8);
              GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
              if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
                goto label_4;
              }
              GT_STORE_P(record_ptr->ptr_0 , (Vtable_003d4780_ptr3 *) ((void *) object_ptr));
            }
            else
            {
              GT_STORE_P(record_ptr->ptr_0 , (Vtable_003d4780_ptr3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_78));
            }
          }
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_78);
        }
        if (object_ptr == 0)
        {
          label_5:
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_148);

        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4);
          GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
            GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
              goto label_5;
            }
            object_ptr = (void *) GT_LOAD_P(void, object->voidptr_148);
          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(void, object->voidptr_148);
          }
        }
      }
      do
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, node_ptr->ptr_4);
        scan_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_8);
        temp_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_c);
        object_ptr->s32_0 = node_ptr->s32_0;
        node_ptr = ((void *) node_ptr) + 16;
        record_ptr = ((void *) object_ptr) + 16;
        GT_STORE_P(object_ptr->ptr_4 , (void *) item_ptr);
        GT_STORE_P(object_ptr->ptr_8 , (void *) scan_ptr);
        GT_STORE_P(object_ptr->ptr_c , (void *) temp_ptr);
        object_ptr = (void *) record_ptr;
      }
      while (((void *) node_ptr) != (((Arg0Object_2ea18a *) ((void *) object + 0x13c))));
      record_ptr->s32_0 = node_ptr->s32_0;
      item_ptr = (void *) FUN_a59f_002bc3e0(object, object->s32_148 + 0xc4, ((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_74) + (-0xc4))), 0);
      if (item_ptr == 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
        goto label_1;
      }
      if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_78) != 0) && ((item_ptr = (void *) FUN_a59f_002bc3e0(object, object->s32_150, GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_78), 1), item_ptr == 0)))
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
        goto label_1;
      }
      FUN_002bc618(object);
      if (object->s32_6c == 0)
      {
        item_ptr = (void *) GT_LOAD_P(void, object->voidptr_140);
      }
      else
      {
        item_ptr = (void *) FUN_00106e00(GT_LOAD_P(void, object->voidptr_6c), object->s32_148, GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_74), object->s32_150, GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_78));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
        if (item_ptr == 0)
          goto label_1;
        item_ptr = (void *) GT_LOAD_P(void, object->voidptr_140);
      }
      FUN_b23f_00105fc8(item_ptr, ((Arg0Object_2ea18a *) ((void *) object + 0x148)), ((Arg0Object_2ea18a *) ((void *) object + 0x150)));
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_168);
      object->s32_164 = 0;
      object->s32_168 = 0;
      if (object_ptr != 0)
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4);
        GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) item_ptr) + (-1)));
          goto label_6;
        }
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_40);
        goto label_7;
      }
      goto label_8;
    }
  }
  else
  {
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 0x144)))
    {
      aux_ptr = (void *) FUN_91c7_0015e4ec(((Arg0Object_2ea18a *) ((void *) object + 0x44)));
      FUN_0038fcd8(&frame.slot_94, object->s32_58, &frame.slot_9c);
      FUN_003bd7c8(frame.slot_54, aux_ptr, &frame.slot_94);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_4c);
      object->u8_158 = frame.slot_54[0];
      node_ptr = (void *) (((Arg0Object_2ea18a *) ((void *) object + 0x160)));
      object->s32_15c = frame.slot_50;
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_4c) != GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_160))
      {
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_4c) == 0)
        {
          record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_4c))[1] + 1;
          record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        if (record_ptr == 0)
        {
          label_9:
          GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));

        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_4);
          GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
              goto label_9;
            }
            GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_4c));
          }
        }
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_4c);
      }
      if ((object_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      if (((void *) (((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_94) + (-0xc))))) == gen_arru8_00571298)
      {
        state = (u8) object->u8_158;
      }
      else
      {
        if (gt_gen_xadd_0035c804(((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_94) + (-4))), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_94) + (-0xc))), &frame.slot_a0);
          state = (u8) object->u8_158;
        }
        else
        {
          state = (u8) object->u8_158;
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
      if ((state != '\0') || ((item_ptr = (void *) GT_LOAD_P(void, object->voidptr_15c), item_ptr == 0)))
        goto label_1;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_160);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
      if (item_ptr != 0)
        goto label_1;
      record_ptr = (void *) (((Arg0Object_2ea18a *) ((void *) object + 0x44)));
      aux_ptr = (void *) FUN_91c7_0015e4ec(record_ptr);
      FUN_0038fcd8(&frame.slot_88, object->s32_58, frame.slot_98);
      FUN_003bd7c8(frame.slot_48, aux_ptr, &frame.slot_88);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_40);
      object->u8_158 = frame.slot_48[0];
      node_ptr = (void *) (((Arg0Object_2ea18a *) ((void *) object + 0x160)));
      object->s32_15c = frame.slot_44;
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_40) != GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_160))
      {
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_40) == 0)
        {
          owner_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_40))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_40))[1] + 1;
          owner_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        if (owner_ptr == 0)
        {
          label_10:
          GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));

        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, owner_ptr->ptr_4);
          GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, owner_ptr->ptr_8);
            GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
              goto label_10;
            }
            GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_40));
          }
        }
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_40);
      }
      if ((object_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      if (((void *) (((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_88) + (-0xc))))) == gen_arru8_00571298)
      {
        state = (u8) object->u8_158;
      }
      else
      {
        if (gt_gen_xadd_0035c804(((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_88) + (-4))), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_88) + (-0xc))), &frame.slot_9d);
          state = (u8) object->u8_158;
        }
        else
        {
          state = (u8) object->u8_158;
        }
      }
      if (state != '\0')
      {
        aux_ptr = (void *) FUN_91c7_0015e4ec(record_ptr);
        FUN_003c3744(&frame.slot_64, aux_ptr, ((Arg0Object_2ea18a *) ((void *) object + 0x58)));
        object->s32_164 = frame.slot_64;
        FUN_003aaf98(((Arg0Object_2ea18a *) ((void *) object + 0x168)), &frame.slot_60);
        if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60) != 0) && ((item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1))))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_obj2, ((LocalView_p2r9g_b15_00_003d4780_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60));
          item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60))[2]);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60))[2], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1)))));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_obj2, ((LocalView_p2r9g_b15_00_003d4780_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_60));
          }
        }
        aux_ptr = (void *) FUN_91c7_0015e4ec(record_ptr);
        FUN_0038fcd8(&frame.slot_8c, object->s32_58, &frame.slot_99);
        FUN_003d437c(&frame.slot_6c, aux_ptr, &frame.slot_8c, &frame.slot_9a, 0x10);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_68);
        object->s32_140 = frame.slot_6c;
        node_ptr = (void *) (((Arg0Object_2ea18a *) ((void *) object + 0x144)));
        if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_68)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_144)))
        {
          if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_68) == 0)
          {
            record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
          }
          else
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_68))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_68))[1] + 1;
            record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
          }
          if (record_ptr == 0)
          {
            label_11:
            GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));

          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
              if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
                goto label_11;
              }
              GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));
            }
            else
            {
              GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_68));
            }
          }
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_68);
        }
        if ((object_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          }
        }
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_8c), gen_arru8_00571298))
        {
          thunk_FUN_00331254(((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_8c) + (-0xc))), &frame.slot_9e);
        }
        object->s32_4 = 0xf5;
        FUN_002bc764(object, 0, object->s32_54, 1, object->s32_68, frame.slot_5c);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
        goto label_1;
      }
      item_ptr = (void *) GT_LOAD_P(void, object->voidptr_15c);
      if (item_ptr == 0)
      {
        GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_object, object->ptr_0)->ptr_c)(object, frame.slot_5c);
        object->s32_4 = 0x144;
        aux_ptr = (void *) FUN_91c7_0015e4ec(record_ptr);
        FUN_0038fcd8(&frame.slot_90, object->s32_58, &frame.slot_9b);
        GT_STORE_P(frame.slot_84 , (void *) ((GenCode ) ((__INTPTR_TYPE__) gen_func_003d4780)));
        frame.slot_80 = 0;
        FUN_003d1f20(aux_ptr, &frame.slot_90, &frame.slot_84, object);
        if (((void *) (((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_90) + (-0xc))))) == gen_arru8_00571298)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
        }
        else
        {
          if (gt_gen_xadd_0035c804(((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_90) + (-4))), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(((LocalView_p2r9g_b15_00_003d4780_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, frame.slot_90) + (-0xc))), &frame.slot_9f);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
          }
        }
        goto label_1;
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_160);
    }
    if (object_ptr != 0)
    {
      GT_STORE_P(object_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, object_ptr->ptr_4) + 1));
    }
    GT_STORE_P(object->ptr_140 , (void *) ((void *) item_ptr));
    node_ptr = (void *) (((Arg0Object_2ea18a *) ((void *) object + 0x144)));
    if (((void *) object_ptr) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_144)))
    {
      if (object_ptr == 0)
      {
        record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      else
      {
        GT_STORE_P(object_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, object_ptr->ptr_4) + 1));
        record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      if (record_ptr == 0)
      {
        label_12:
        GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));

      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_2, GT_LOAD_P(Vtable_003d4780_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
            goto label_12;
          }
          GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) object_ptr));
        }
      }
    }
    if (object_ptr == 0)
    {
      label_8:
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_40);

    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        label_6:
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_8;
        }

        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_40);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, object->ptr_40);
      }
    }
    label_7:
    object_ptr->s32_0 = object->s32_140;

    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object->ptr_144);
    node_ptr = (void *) &object_ptr->ptr_4;
    if (item_ptr != GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4))
    {
      if (item_ptr == 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      else
      {
        item_ptr->s32_4 = item_ptr->s32_4 + 1;
        object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      if (object_ptr == 0)
      {
        label_13:
        GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) item_ptr));

      }
      else
      {
        scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4);
        GT_STORE_P(object_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_13;
          }
          GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) item_ptr));
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) item_ptr));
        }
      }
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_ptr, frame.slot_58);
  label_1:
  if ((object_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d4780_tmp2, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003d4780_1, GT_LOAD_P(Vtable_003d4780_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }

  return;
}
