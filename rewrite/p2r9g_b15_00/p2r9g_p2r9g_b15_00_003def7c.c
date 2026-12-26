/* GT PSP EBOOT 0x003def7c - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003def7c(Arg0Object_abcbf8 *object)
{
  Frame_003def7c frame;
  s8 state;
  void *aux_ptr;
  void *cursor;
  LocalView_p2r9g_b15_00_003def7c_ptr *object_ptr;
  LocalView_p2r9g_b15_00_003def7c_ptr2 *item_ptr;
  LocalView_p2r9g_b15_00_003def7c_ptr3 *node_ptr;
  LocalView_p2r9g_b15_00_003def7c_ptr4 *record_ptr;
  LocalView_p2r9g_b15_00_003def7c_ptr5 *owner_ptr;
  LocalView_p2r9g_b15_00_003def7c_tmp3 *target_ptr;
  void *temp_ptr;
  u8 *object_bytes = (u8 *) object;
  object_ptr = (void *) (&object->s32_4);
  FUN_003dd528(frame.slot_40, object);
  GT_LOAD_FN(Vcall_003def7c_4, GT_LOAD_P(Vtable_003def7c_object, object->ptr_0)->ptr_c)(object, 0);
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (temp_ptr == ((void *) ((__INTPTR_TYPE__) 0xa1)))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003def7c_1, object->ptr_8)->s32_a8 == 0)
    {
      object->s32_68 = GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003def7c_1, object->ptr_8)->s32_b8;
      aux_ptr = (void *) FUN_91c7_0015e4ec(((void *) object) + 0x40);
      FUN_0038fcd8(&frame.slot_60, object->s32_54, &frame.slot_6a);
      FUN_003c328c(&frame.slot_50, aux_ptr, &frame.slot_60, object->s32_68, object->s32_64);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_4c);
      object->s32_78 = frame.slot_50;
      owner_ptr = (void *) (&object->ptr_7c);
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_4c)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, object->ptr_7c)))
      {
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_4c) == 0)
        {
          record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_4c))[1] + 1;
          record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
        }
        if (record_ptr == 0)
        {
          label_1:
          GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003def7c_ptr5 *) item_ptr);

        }
        else
        {
          cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
          GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr4, record_ptr->ptr_0)->ptr_8)(record_ptr);
            cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
              goto label_1;
            }
            GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003def7c_ptr5 *) item_ptr);
          }
          else
          {
            GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003def7c_ptr5 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_4c));
          }
        }
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_4c);
      }
      if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
        cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
        GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        }
      }
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_60), gen_arru8_00571298))
      {
        thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_60) + (-0xc), &frame.slot_6e);
      }
      object_ptr->s32_0 = 0xb3;
      FUN_002bc448(object, (void *) ((__INTPTR_TYPE__) object->s32_78), object->s32_68, frame.slot_40);
      goto label_2;
    }
  }
  else
  {
    if (((s32) (__INTPTR_TYPE__) temp_ptr) < 0xa2)
    {
      if (temp_ptr != 0)
      {
        goto label_2;
      }
      aux_ptr = (void *) FUN_91c7_0015e4ec(((void *) object) + 0x40);
      FUN_0038fcd8(&frame.slot_5c, object->s32_54, &frame.slot_69);
      FUN_003bd7c8(frame.slot_2c, aux_ptr, &frame.slot_5c);
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, frame.slot_24);
      object->u8_6c = frame.slot_2c[0];
      record_ptr = (void *) (&object->ptr_74);
      object->s32_70 = frame.slot_28;
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, frame.slot_24)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_tmp3, object->ptr_74)))
      {
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, frame.slot_24) == 0)
        {
          node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, frame.slot_24))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, frame.slot_24))[1] + 1;
          node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
        }
        if (node_ptr == 0)
        {
          label_3:
          GT_STORE_P(record_ptr->ptr_0 , (Vtable_003def7c_ptr4 *) owner_ptr);

        }
        else
        {
          cursor = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
            cursor = (void *) GT_LOAD_P(void, node_ptr->voidptr_8);
            GT_STORE_P(node_ptr->ptr_8 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr);
              goto label_3;
            }
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003def7c_ptr4 *) owner_ptr);
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003def7c_ptr4 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, frame.slot_24));
          }
        }
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, frame.slot_24);
      }
      if ((owner_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4), GT_STORE_P(owner_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr5, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        cursor = (void *) GT_LOAD_P(void, owner_ptr->voidptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr5, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
        }
      }
      if ((GT_LOAD_P(u8, frame.slot_5c) + (-0xc)) == gen_arru8_00571298)
      {
        state = (u8) object->u8_6c;
      }
      else
      {
        if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_5c) + (-4), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_5c) + (-0xc), &frame.slot_6d);
          state = (u8) object->u8_6c;
        }
        else
        {
          state = (u8) object->u8_6c;
        }
      }
      if (state != '\0')
      {
        aux_ptr = (void *) FUN_91c7_0015e4ec(((void *) object) + 0x40);
        FUN_003c3744(&frame.slot_48, aux_ptr, &object->s32_54);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_44);
        object->s32_80 = frame.slot_48;
        owner_ptr = (LocalView_p2r9g_b15_00_003def7c_ptr5 *) (object_bytes + 132);
        if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_44)) != GT_LOAD_P(void, object->voidptr_84))
        {
          if (GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_44) == 0)
          {
            record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
          }
          else
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_44))[1] + 1;
            record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
          }
          if (record_ptr == 0)
          {
            label_4:
            GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003def7c_ptr5 *) item_ptr);

          }
          else
          {
            cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr4, record_ptr->ptr_0)->ptr_8)(record_ptr);
              cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
              if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
                goto label_4;
              }
              GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003def7c_ptr5 *) item_ptr);
            }
            else
            {
              GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003def7c_ptr5 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_44));
            }
          }
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr2, frame.slot_44);
        }
        if (item_ptr == 0)
        {
          label_5:
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_50);

        }
        else
        {
          cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
          GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
            cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
            GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
              goto label_5;
            }
            temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_50);
          }
          else
          {
            temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_50);
          }
        }
        FUN_002bc4b4(object, 0, temp_ptr, 1, 0);
        object_ptr->s32_0 = 0xa1;
        GT_LOAD_FN(Vcall_003def7c_4, GT_LOAD_P(Vtable_003def7c_object, object->ptr_0)->ptr_c)(object, frame.slot_40);
        GT_LOAD_FN(Vcall_003def7c_1, GT_LOAD_P(Vtable_003def7c_obj1, ((LocalView_p2r9g_b15_00_003def7c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003def7c_1, object->ptr_8))->ptr_0)->ptr_8)(((LocalView_p2r9g_b15_00_003def7c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003def7c_1, object->ptr_8)));
        goto label_2;
      }
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_70);
      if (temp_ptr == 0)
      {
        GT_LOAD_FN(Vcall_003def7c_4, GT_LOAD_P(Vtable_003def7c_object, object->ptr_0)->ptr_c)(object, frame.slot_40);
        object_ptr->s32_0 = 0xcd;
        aux_ptr = (void *) FUN_91c7_0015e4ec(((void *) object) + 0x40);
        FUN_0038fcd8(&frame.slot_64, object->s32_54, &frame.slot_6b);
        GT_STORE_P(frame.slot_58 , (void *) ((GenCode ) ((__INTPTR_TYPE__) (gen_func_003def7c))));
        frame.slot_54 = 0;
        FUN_003dd91c(aux_ptr, &frame.slot_64, &frame.slot_58, object);
        if ((GT_LOAD_P(u8, frame.slot_64) + (-0xc)) == gen_arru8_00571298)
        {
        }
        else
        {
          if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_64) + (-4), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_64) + (-0xc), &frame.slot_6f);
          }
          else
          {
          }
        }
        goto label_2;
      }
      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_tmp3, object->ptr_74);
      label_6:
      GT_STORE_P(object->ptr_78 , (void *) temp_ptr);

      object_ptr = (LocalView_p2r9g_b15_00_003def7c_ptr *) (object_bytes + 124);
      if (((void *) target_ptr) != GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr5, object->ptr_7c))
      {
        if (target_ptr != 0)
        {
          target_ptr->s32_4 = target_ptr->s32_4 + 1;
        }
        item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        if (item_ptr == 0)
        {
          label_7:
          GT_STORE_P(object_ptr->ptr_0 , (Vtable_003def7c_ptr *) target_ptr);

        }
        else
        {
          cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
          GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
            cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
            GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
              goto label_7;
            }
            GT_STORE_P(object_ptr->ptr_0 , (Vtable_003def7c_ptr *) target_ptr);
          }
          else
          {
            GT_STORE_P(object_ptr->ptr_0 , (Vtable_003def7c_ptr *) target_ptr);
          }
        }
      }
      label_8:
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_5c);

    }
    else
    {
      if (temp_ptr != ((void *) ((__INTPTR_TYPE__) 0xb3)))
      {
        if (temp_ptr != ((void *) ((__INTPTR_TYPE__) 0xcd)))
          goto label_2;
        aux_ptr = (void *) FUN_91c7_0015e4ec((Arg0Object_abcbf8 *) (object_bytes + 64));
        FUN_0038fcd8(&frame.slot_68, object->s32_54, &frame.slot_6c);
        FUN_003bd7c8(frame.slot_38, aux_ptr, &frame.slot_68);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr, frame.slot_30);
        object->u8_6c = frame.slot_38[0];
        item_ptr = (LocalView_p2r9g_b15_00_003def7c_ptr2 *) (object_bytes + 116);
        object->s32_70 = frame.slot_34;
        if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr, frame.slot_30)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_tmp3, object->ptr_74)))
        {
          if (GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr, frame.slot_30) == 0)
          {
            owner_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
          }
          else
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr, frame.slot_30))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr, frame.slot_30))[1] + 1;
            owner_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
          }
          if (owner_ptr == 0)
          {
            label_9:
            GT_STORE_P(item_ptr->ptr_0 , (Vtable_003def7c_ptr2 *) object_ptr);

          }
          else
          {
            cursor = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
            GT_STORE_P(owner_ptr->ptr_4 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr5, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
              cursor = (void *) GT_LOAD_P(void, owner_ptr->voidptr_8);
              GT_STORE_P(owner_ptr->ptr_8 , (void *) (cursor + (-1)));
              if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr5, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
                goto label_9;
              }
              GT_STORE_P(item_ptr->ptr_0 , (Vtable_003def7c_ptr2 *) object_ptr);
            }
            else
            {
              GT_STORE_P(item_ptr->ptr_0 , (Vtable_003def7c_ptr2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr, frame.slot_30));
            }
          }
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_ptr, frame.slot_30);
        }
        if ((object_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          }
        }
        if ((GT_LOAD_P(u8, frame.slot_68) + (-0xc)) == gen_arru8_00571298)
        {
          state = (u8) object->u8_6c;
        }
        else
        {
          if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_68) + (-4), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_68) + (-0xc), &frame.slot_70);
            state = (u8) object->u8_6c;
          }
          else
          {
            state = (u8) object->u8_6c;
          }
        }
        if (state != '\0')
          goto label_2;
        temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_70);
        if (temp_ptr == 0)
          goto label_2;
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_tmp3, object->ptr_74);
        goto label_6;
      }
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003def7c_1, object->ptr_8)->s32_a8 != 0)
        goto label_2;
      if (((GenCode ) GT_LOAD_FN(Vcall_003def7c_3, object->ptr_60)) == 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_84);
      }
      else
      {
        GT_LOAD_FN(Vcall_003def7c_3, object->ptr_60)(object->s32_78);
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_84);
      }
      object->s32_80 = 0;
      object->s32_84 = 0;
      if (object_ptr == 0)
        goto label_8;
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_5c);
        }
        else
        {
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_5c);
        }
      }
      else
      {
        temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_5c);
      }
    }
    GT_LOAD_FN(Vcall_003def7c_4, object->ptr_58)((Arg0Object_abcbf8 *) (object_bytes + 120), temp_ptr);
  }
  label_2:
  if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_obj2, ((LocalView_p2r9g_b15_00_003def7c_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c));
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003def7c_2, GT_LOAD_P(Vtable_003def7c_obj2, ((LocalView_p2r9g_b15_00_003def7c_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b15_00_003def7c_obj2, frame.slot_3c));
    }
  }

  return;
}
