/* GT PSP EBOOT 0x003c3ed8 - leaf helper */
#include "p2r9s_b15_00.h"
void fn_str_coursedata_003c3ed8(Arg0Object_ce18cd *object)
{
  Frame_003c3ed8 frame;
  s8 state;
  void *aux_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_tmp2 *object_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_ptr *item_ptr;
  void *cursor;
  void *scan_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_ptr2 *node_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_ptr3 *record_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_ptr4 *owner_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_tmp5 *target_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_ptr5 *slot_ptr;
  LocalView_p2r9s_b15_00_003c3ed8_ptr6 *entry_ptr;
  u8 *object_bytes = (u8 *) object;
  owner_ptr = (void *) (&object->ptr_4);
  FUN_003bcda8(frame.slot_7c, object);
  GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_object, object->ptr_0)->ptr_c)(object, 0);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_4);
  if (object_ptr == ((void *) ((__INTPTR_TYPE__) 0x9c)))
  {
    node_ptr = (void *) (&object->s32_84);
    aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
    FUN_0038fcd8(&frame.slot_cc, GT_LOAD_P(void, gen_ptr_004dd28c), &frame.slot_e4);
    FUN_003bd7c8(frame.slot_54, aux_ptr, &frame.slot_cc);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_4c);
    object->u8_7c = frame.slot_54[0];
    object->s32_80 = frame.slot_50;
    if (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_4c)) != GT_LOAD_P(void, object->voidptr_84))
    {
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_4c) == 0)
      {
        slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      else
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_4c))[1] + 1;
        slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      if (slot_ptr == 0)
      {
        label_1:
        GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) record_ptr);

      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_4);
        GT_STORE_P(slot_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_8);
          GT_STORE_P(slot_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr);
            goto label_1;
          }
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) record_ptr);
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_4c));
        }
      }
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_4c);
    }
    if ((record_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
      }
    }
    if (((void *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_cc) + (-0xc))))) == gen_arru8_00571298)
    {
      state = (u8) object->u8_7c;
    }
    else
    {
      if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_cc) + (-4))), 0xffffffff) < 1)
      {
        thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_cc) + (-0xc))), &frame.slot_ec);
        state = (u8) object->u8_7c;
      }
      else
      {
        state = (u8) object->u8_7c;
      }
    }
    if (state != '\0')
      goto label_2;
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
    if (object_ptr == 0)
      goto label_2;
    record_ptr = (void *) GT_LOAD_P(void, object->voidptr_84);
    label_3:
    if (record_ptr != 0)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4)) + 1));
    }

    GT_STORE_P(object->ptr_88 , (void *) ((void *) object_ptr));
    node_ptr = (LocalView_p2r9s_b15_00_003c3ed8_ptr2 *) (object_bytes + 140);
    if (((void *) record_ptr) != ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_8c)))
    {
      if (record_ptr == 0)
      {
        slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4)) + 1));
        slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      if (slot_ptr == 0)
      {
        label_4:
        GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) record_ptr);

      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_4);
        GT_STORE_P(slot_ptr->ptr_4 , (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) (((u8 *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_8);
          GT_STORE_P(slot_ptr->ptr_8 , (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) (((u8 *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr);
            goto label_4;
          }
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) record_ptr);
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) record_ptr);
        }
      }
    }
    if (record_ptr == 0)
    {
      label_5:
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);

    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) (((u8 *) object_ptr) + (-1)));
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (((u8 *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
          goto label_5;
        }
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
    }
    label_6:
    if (GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_1, object_ptr->ptr_48)->s32_74 == 0)
    {
      aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
      FUN_0038fcd8(&frame.slot_d0, GT_LOAD_P(void, gen_ptr_004dd288), &frame.slot_e5);
      FUN_003bd7c8(frame.slot_60, aux_ptr, &frame.slot_d0);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_58);
      object->u8_7c = frame.slot_60[0];
      node_ptr = (LocalView_p2r9s_b15_00_003c3ed8_ptr2 *) (object_bytes + 132);
      object->s32_80 = frame.slot_5c;
      if (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_58)) != GT_LOAD_P(void, object->voidptr_84))
      {
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_58) == 0)
        {
          slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_58))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_58))[1] + 1;
          slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        if (slot_ptr == 0)
        {
          label_7:
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) ((void *) record_ptr));

        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_4);
          GT_STORE_P(slot_ptr->ptr_4 , (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + (-1))));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_8);
            GT_STORE_P(slot_ptr->ptr_8 , (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + (-1))));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr);
              goto label_7;
            }
            GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) ((void *) record_ptr));
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_58));
          }
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_58);
      }
      if ((record_ptr != 0) && ((object_ptr = (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
        object_ptr = (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
        }
      }
      if (((void *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d0) + (-0xc))))) == gen_arru8_00571298)
      {
        state = (u8) object->u8_7c;
      }
      else
      {
        if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d0) + (-4))), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d0) + (-0xc))), &frame.slot_ed);
          state = (u8) object->u8_7c;
        }
        else
        {
          state = (u8) object->u8_7c;
        }
      }
      if (state != '\0')
      {
        record_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0xa0)));
        aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
        FUN_003c3744(&frame.slot_a4, aux_ptr, gen_tbl_004dd288);
        object->s32_9c = frame.slot_a4;
        if (((void *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_a0))) != ((void *) GT_LOAD_P(void, object->voidptr_a0)))
        {
          if (GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_a0) != 0)
          {
            GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_a0)->s32_4 = GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_a0)->s32_4 + 1;
          }
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
          if (node_ptr == 0)
          {
            label_8:
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_a0))));

          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_4);
            GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_8);
              GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
              if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
                goto label_8;
              }
              GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_a0))));
            }
            else
            {
              GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_a0))));
            }
          }
        }
        FUN_003aac80(&frame.slot_a0);
        FUN_002bc4b4(object, 0, ((Arg0Object_ce18cd *) ((void *) object + 0x5c)), 1, 0);
        owner_ptr->s32_0 = 0xbc;
        GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_object, object->ptr_0)->ptr_c)(object, frame.slot_7c);
        GT_LOAD_FN(Vcall_003c3ed8_1, GT_LOAD_P(Vtable_003c3ed8_obj1, ((LocalView_p2r9s_b15_00_003c3ed8_obj1 *) ((void *) GT_LOAD_P(void, object->voidptr_8)))->ptr_0)->ptr_8)(((LocalView_p2r9s_b15_00_003c3ed8_obj1 *) ((void *) GT_LOAD_P(void, object->voidptr_8))));
        goto label_2;
      }
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
      if (object_ptr == 0)
      {
        GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_object, object->ptr_0)->ptr_c)(object, frame.slot_7c);
        owner_ptr->s32_0 = 0xe7;
        aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
        FUN_0038fcd8(&frame.slot_d8, GT_LOAD_P(void, gen_ptr_004dd28c), &frame.slot_e7);
        GT_STORE_P(frame.slot_b4 , (void *) ((GenCode ) ((__INTPTR_TYPE__) fn_str_coursedata_003c3ed8)));
        frame.slot_b0 = 0;
        FUN_003bdafc(aux_ptr, &frame.slot_d8, &frame.slot_b4, object);
        if (((void *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d8) + (-0xc))))) == gen_arru8_00571298)
        {
        }
        else
        {
          if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d8) + (-4))), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d8) + (-0xc))), &frame.slot_ef);
          }
          else
          {
          }
        }
        goto label_2;
      }
      owner_ptr = (void *) GT_LOAD_P(void, object->voidptr_84);
      label_9:
      if (owner_ptr != 0)
      {
        GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4)) + 1));
      }

      GT_STORE_P(object->ptr_94 , (void *) ((void *) object_ptr));
      record_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0x98)));
      if (((void *) owner_ptr) != ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_98)))
      {
        if (owner_ptr == 0)
        {
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
        }
        else
        {
          GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4)) + 1));
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
        }
        if (node_ptr == 0)
        {
          label_10:
          GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) owner_ptr)));

        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_8);
            GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
              goto label_10;
            }
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) owner_ptr)));
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) owner_ptr)));
          }
        }
      }
      if (owner_ptr == 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4);
        GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_8);
          GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr, 0);
            object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
        }
      }
    }

    label_11:
    owner_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0x94)));

    target_ptr = (void *) GT_LOAD_P(void, object->voidptr_38);
    record_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0x88)));
    if (owner_ptr->s32_0 == 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_1, object_ptr->ptr_48)->voidptr_74);
      target_ptr->u32_24 = 0;
      GT_STORE_P(target_ptr->ptr_20 , (void *) ((void *) aux_ptr));
    }
    else
    {
      target_ptr->s32_24 = owner_ptr->s32_0;
      target_ptr->u32_20 = 0;
    }
    FUN_0010273c(((void *) target_ptr) + 0x34, record_ptr);
    node_ptr = (void *) (((void *) target_ptr) + 0x1c);
    FUN_0010cc7c(((void *) target_ptr) + 0x528, GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_4, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_48)->u32_4c, ((void *) target_ptr) + 0x20);
    GT_STORE_P(target_ptr->ptr_18 , (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0));
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_8c);
    if (object_ptr == GT_LOAD_P(void, target_ptr->voidptr_1c))
    {
      object_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
    }
    else
    {
      if (object_ptr != 0)
      {
        object_ptr->s32_4 = object_ptr->s32_4 + 1;
      }
      record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      if (record_ptr == 0)
      {
        label_12:
        GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) ((void *) object_ptr));

      }
      else
      {
        scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
          scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
            goto label_12;
          }
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) ((void *) object_ptr));
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) ((void *) object_ptr));
        }
      }
      object_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
    }
    GT_STORE_P(target_ptr->ptr_28 , (void *) object_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_98);
    owner_ptr = (void *) (((void *) target_ptr) + 0x2c);
    if (object_ptr != GT_LOAD_P(void, target_ptr->voidptr_2c))
    {
      if (object_ptr == 0)
      {
        record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
      }
      else
      {
        object_ptr->s32_4 = object_ptr->s32_4 + 1;
        record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
      }
      if (record_ptr == 0)
      {
        label_13:
        GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003c3ed8_ptr4 *) ((void *) object_ptr));

      }
      else
      {
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) target_ptr) + (-1)));
        if (target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
          target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) target_ptr) + (-1)));
          if (target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
            goto label_13;
          }
          GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003c3ed8_ptr4 *) ((void *) object_ptr));
        }
        else
        {
          GT_STORE_P(owner_ptr->ptr_0 , (Vtable_003c3ed8_ptr4 *) ((void *) object_ptr));
        }
      }
    }
  }
  else
  {
    if (((s32) (__INTPTR_TYPE__) object_ptr) < 0x9d)
    {
      if (object_ptr == 0)
      {
        aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
        FUN_0038fcd8(&frame.slot_c0, GT_LOAD_P(void, gen_ptr_004dd28c), frame.slot_e0);
        FUN_003bd7c8(frame.slot_48, aux_ptr, &frame.slot_c0);
        object->u8_7c = frame.slot_48[0];
        record_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0x84)));
        object->s32_80 = frame.slot_44;
        if (((void *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_40[0]))) != ((void *) GT_LOAD_P(void, object->voidptr_84)))
        {
          if (GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_40[0]) != 0)
          {
            GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_40[0])->s32_4 = GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_40[0])->s32_4 + 1;
          }
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
          if (node_ptr == 0)
          {
            label_14:
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_40[0]))));

          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_4);
            GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_8);
              GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
              if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
                goto label_14;
              }
              GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_40[0]))));
            }
            else
            {
              GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003c3ed8_2, frame.slot_40[0]))));
            }
          }
        }
        FUN_003aac80(frame.slot_40);
        if (((void *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c0) + (-0xc))))) == gen_arru8_00571298)
        {
          state = (u8) object->u8_7c;
        }
        else
        {
          if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c0) + (-4))), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c0) + (-0xc))), &frame.slot_e9);
            state = (u8) object->u8_7c;
          }
          else
          {
            state = (u8) object->u8_7c;
          }
        }
        if (state != '\0')
        {
          record_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0xa0)));
          aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
          FUN_003c3744(&frame.slot_84, aux_ptr, gen_tbl_004dd28c);
          object->s32_9c = frame.slot_84;
          if (((void *) ((void *) GT_LOAD_P(u8, frame.slot_80))) != ((void *) GT_LOAD_P(void, object->voidptr_a0)))
          {
            if (GT_LOAD_P(u8, frame.slot_80) != 0)
            {
              *((s32 *) (GT_LOAD_P(u8, frame.slot_80) + 4)) = (*((s32 *) (GT_LOAD_P(u8, frame.slot_80) + 4))) + 1;
            }
            node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
            if (node_ptr == 0)
            {
              label_15:
              GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(u8, frame.slot_80))));

            }
            else
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_4);
              GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
              if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_8);
                GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
                if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
                  goto label_15;
                }
                GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(u8, frame.slot_80))));
              }
              else
              {
                GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) GT_LOAD_P(u8, frame.slot_80))));
              }
            }
          }
          FUN_003aac80(&frame.slot_80);
          node_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0x8c)));
          aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
          FUN_0038fcd8(&frame.slot_c4, GT_LOAD_P(void, gen_ptr_004dd28c), &frame.slot_e1);
          FUN_003c3948(&frame.slot_8c, aux_ptr, &frame.slot_c4, &frame.slot_e2, 0x10);
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_88);
          object->s32_88 = frame.slot_8c;
          if (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_88)) != ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_8c)))
          {
            if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_88) == 0)
            {
              slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            else
            {
              ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_88))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_88))[1] + 1;
              slot_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            if (slot_ptr == 0)
            {
              label_16:
              GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) ((void *) record_ptr));

            }
            else
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_4);
              GT_STORE_P(slot_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
              if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr);
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, slot_ptr->ptr_8);
                GT_STORE_P(slot_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
                if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr);
                  goto label_16;
                }
                GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) ((void *) record_ptr));
              }
              else
              {
                GT_STORE_P(node_ptr->ptr_0 , (Vtable_003c3ed8_ptr2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_88));
              }
            }
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr3, frame.slot_88);
          }
          if ((record_ptr != 0) && ((object_ptr = (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
            object_ptr = (LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
            }
          }
          if (((void *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c4) + (-0xc))))) == gen_arru8_00571298)
          {
            object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
          else
          {
            if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c4) + (-4))), 0xffffffff) < 1)
            {
              thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c4) + (-0xc))), &frame.slot_ea);
              object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
            }
            else
            {
              object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
            }
          }
          FUN_002bc32c(object, ((Arg0Object_ce18cd *) ((void *) object + 0x3c)), object_ptr, 0x110);
          owner_ptr->s32_0 = 0x69;
          FUN_002bc388(object, frame.slot_7c);
          goto label_2;
        }
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
        if (object_ptr == 0)
        {
          GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_object, object->ptr_0)->ptr_c)(object, frame.slot_7c);
          owner_ptr->s32_0 = 0x9c;
          aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
          FUN_0038fcd8(&frame.slot_c8, GT_LOAD_P(void, gen_ptr_004dd28c), &frame.slot_e3);
          GT_STORE_P(frame.slot_9c , (void *) ((GenCode ) ((__INTPTR_TYPE__) fn_str_coursedata_003c3ed8)));
          frame.slot_98 = 0;
          FUN_003bdafc(aux_ptr, &frame.slot_c8, &frame.slot_9c, object);
          if (((void *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c8) + (-0xc))))) == gen_arru8_00571298)
          {
          }
          else
          {
            if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c8) + (-4))), 0xffffffff) < 1)
            {
              thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_c8) + (-0xc))), &frame.slot_eb);
            }
            else
            {
            }
          }
          goto label_2;
        }
        record_ptr = (void *) GT_LOAD_P(void, object->voidptr_84);
        goto label_3;
      }
      if (object_ptr != ((void *) ((__INTPTR_TYPE__) 0x69)))
      {
        goto label_2;
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_18);
      if (object_ptr != 0)
      {
        if ((*((s16 *) (GT_LOAD_P(u8, object_ptr->ptr_14) + 2))) == 1)
        {
          owner_ptr = (void *) FUN_0015e4f4(object->s32_38 + 8);
          if (owner_ptr->s32_0 == 0)
          {
            frame.slot_74 = 0;
            GT_STORE_P(frame.slot_70 , 0);
            label_17:
            target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14);

          }
          else
          {
            aux_ptr = (void *) FUN_0015e5e0((void *) ((__INTPTR_TYPE__) owner_ptr->s32_0), *((u32 *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14) + 0xc)))), *((u32 *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14) + 4)))));
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4);
            target_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
            if (record_ptr != 0)
            {
              GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4)) + 1));
              owner_ptr = (void *) (((u8 *) record_ptr) + 4);
              owner_ptr->s32_0 = owner_ptr->s32_0 + 1;
              owner_ptr->s32_0 = owner_ptr->s32_0 + 1;
            }
            frame.slot_74 = (u32) ((__UINTPTR_TYPE__) aux_ptr);
            GT_STORE_P(frame.slot_70 , (void *) FUN_0035e344(0x18));
            GT_LOAD_P(u32, frame.slot_70)[1] = (u32) ((__UINTPTR_TYPE__) ((void *) ((u32 *) ((__INTPTR_TYPE__) 1))));
            *GT_LOAD_P(u32, frame.slot_70) = (u32) ((__UINTPTR_TYPE__) gen_tbl_004befa8);
            GT_LOAD_P(u32, frame.slot_70)[2] = (u32) ((__UINTPTR_TYPE__) ((void *) ((u32 *) ((__INTPTR_TYPE__) 1))));
            GT_LOAD_P(u32, frame.slot_70)[3] = (u32) ((__UINTPTR_TYPE__) ((void *) ((void *) aux_ptr)));
            GT_LOAD_P(u32, frame.slot_70)[4] = (u32) ((__UINTPTR_TYPE__) ((void *) ((void *) target_ptr)));
            GT_LOAD_P(u32, frame.slot_70)[5] = (u32) ((__UINTPTR_TYPE__) ((void *) ((void *) record_ptr)));
            if (record_ptr != 0)
            {
              GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4)) + 1));
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4);
              GT_STORE_P(record_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
              if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
                scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
                GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
                if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
                }
              }
            }
            if (GT_LOAD_P(u32, frame.slot_70) == 0)
            {
              FUN_0015e64c(target_ptr, aux_ptr);
            }
            if ((record_ptr != 0) && ((target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) target_ptr) + (-1))), target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) target_ptr) + (-1)));
              if (target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
              }
            }
            FUN_0038a380(&frame.slot_70, aux_ptr, aux_ptr);
            if (record_ptr == 0)
            {
              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14);
            }
            else
            {
              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4);
              GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) target_ptr) + (-1)));
              if (target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
                target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
                GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) target_ptr) + (-1)));
                if (target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
                  goto label_17;
                }
                target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14);
              }
              else
              {
                target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14);
              }
            }
          }
          target_ptr->u32_8 = frame.slot_74;
          target_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, target_ptr->ptr_11c);
          if (item_ptr == GT_LOAD_P(void, target_ptr->voidptr_120))
          {
            fn_str_vector_m_insert_aux_003bc9ec(((void *) target_ptr) + 0x118, GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, target_ptr->ptr_11c), &frame.slot_74);
          }
          else
          {
            scan_ptr = 0;
            if (item_ptr != 0)
            {
              item_ptr->u32_0 = frame.slot_74;
              GT_STORE_P(item_ptr->ptr_4 , (void *) GT_LOAD_P(u32, frame.slot_70));
              if (GT_LOAD_P(u32, frame.slot_70) != 0)
              {
                GT_LOAD_P(u32, frame.slot_70)[1] = (u32) ((__UINTPTR_TYPE__) ((void *) ((void *) ((__INTPTR_TYPE__) (GT_LOAD_P(u32, frame.slot_70)[1] + 1)))));
              }
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, target_ptr->ptr_11c);
            }
            GT_STORE_P(target_ptr->ptr_11c , (void *) (scan_ptr + 8));
          }
          FUN_002bc584(object, *((u32 *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14) + 8)))), 1);
          FUN_003aac80(&frame.slot_70);
          object_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_object, object->ptr_0);
        }
        else
        {
          target_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          owner_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
          scan_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
          aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14) + 0xc)))));
          if (scan_ptr == 0)
          {
            frame.slot_94 = 0;
            GT_STORE_P(frame.slot_90 , 0);
          }
          else
          {
            FUN_00330888(scan_ptr + 0x6c);
            aux_ptr = (void *) FUN_00328b18(scan_ptr + 8, aux_ptr, 0x80);
            FUN_00330b24(scan_ptr + 0x6c);
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4);
            scan_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
            if (record_ptr != 0)
            {
              GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4)) + 1));
              owner_ptr = (void *) (((u8 *) record_ptr) + 4);
              owner_ptr->s32_0 = owner_ptr->s32_0 + 1;
              owner_ptr->s32_0 = owner_ptr->s32_0 + 1;
            }
            frame.slot_94 = (u32) ((__UINTPTR_TYPE__) aux_ptr);
            GT_STORE_P(frame.slot_90 , (void *) FUN_0035e344(0x18));
            GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90))[1], (void *) ((void *) ((LocalView_p2r9s_b15_00_003c3ed8_ptr *) ((__INTPTR_TYPE__) 1))));
            GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90)->ptr_0 , (void *) gen_tbl_004bef90);
            GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90))[2], (void *) ((void *) ((LocalView_p2r9s_b15_00_003c3ed8_ptr *) ((__INTPTR_TYPE__) 1))));
            GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90))[3], (void *) ((void *) ((void *) aux_ptr)));
            GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90))[4], (void *) ((void *) ((void *) scan_ptr)));
            GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90))[5], (void *) ((void *) ((void *) record_ptr)));
            if (record_ptr != 0)
            {
              GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4)) + 1));
              cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4);
              GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
              if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
                cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
                GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
                if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
                }
              }
            }
            if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90) == 0)
            {
              FUN_003b93b4(scan_ptr, aux_ptr);
            }
            if ((record_ptr != 0) && ((scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (scan_ptr + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
              if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
              }
            }
            FUN_0038a380(&frame.slot_90, aux_ptr, aux_ptr);
            if ((record_ptr != 0) && ((scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (scan_ptr + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
              if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
              }
            }
          }
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90);
          entry_ptr = (void *) (((void *) target_ptr) + 0x114);
          target_ptr->u32_110 = frame.slot_94;
          if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90) != GT_LOAD_P(void, target_ptr->voidptr_114))
          {
            if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90) != 0)
            {
              ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90))[1] + 1;
            }
            owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, entry_ptr->ptr_0);
            if (owner_ptr == 0)
            {
              label_18:
              GT_STORE_P(entry_ptr->ptr_0 , (void *) item_ptr);

            }
            else
            {
              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4);
              GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) target_ptr) + (-1)));
              if (target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
                target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_8);
                GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) target_ptr) + (-1)));
                if (target_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr, 0);
                  goto label_18;
                }
                GT_STORE_P(entry_ptr->ptr_0 , (void *) item_ptr);
              }
              else
              {
                GT_STORE_P(entry_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr, frame.slot_90));
              }
            }
          }
          FUN_003aac80(&frame.slot_90);
          *((u32 *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14) + 8)))) = *((u32 *) (GT_LOAD_P(void, object->voidptr_88) + 0x110));
          FUN_002bc584(object, *((u32 *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp5, object_ptr->ptr_14) + 8)))), 0);
          object_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_object, object->ptr_0);
        }
        GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_object, object->ptr_0)->ptr_c)(object, frame.slot_7c);
        goto label_2;
      }
      if ((*((s32 *) (GT_LOAD_P(void, object->voidptr_8) + 0xa8))) != 0)
        goto label_2;
      FUN_00101d18(object->s32_88);
      FUN_001021d0(gt_ptr_from_u32((u32)object->s32_88));
      frame.slot_bc = object->s32_9c;
      frame.slot_b8 = object->s32_a0;
      object->s32_9c = 0;
      object->s32_a0 = 0;
      FUN_003aac80(&frame.slot_b8);
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      goto label_6;
    }
    if (object_ptr == ((void *) ((__INTPTR_TYPE__) 0xcd)))
    {
      if ((*((s32 *) (GT_LOAD_P(void, object->voidptr_8) + 0xa8))) != 0)
        goto label_2;
      FUN_000fd53c(object->s32_94);
      owner_ptr = (void *) GT_LOAD_P(void, object->voidptr_a0);
      object->s32_9c = 0;
      object->s32_a0 = 0;
      if (owner_ptr == 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4);
        GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_8);
          GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr, 0);
            object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
        }
      }
      goto label_11;
    }
    if (object_ptr == ((void *) ((__INTPTR_TYPE__) ((s32) 0xe7))))
    {
      record_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0x84)));
      aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
      FUN_0038fcd8(&frame.slot_dc, GT_LOAD_P(void, gen_ptr_004dd288), &frame.slot_e8);
      FUN_003bd7c8(frame.slot_6c, aux_ptr, &frame.slot_dc);
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr4, frame.slot_64);
      object->u8_7c = frame.slot_6c[0];
      object->s32_80 = frame.slot_68;
      if (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr4, frame.slot_64)) != ((void *) GT_LOAD_P(void, object->voidptr_84)))
      {
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr4, frame.slot_64) == 0)
        {
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr4, frame.slot_64))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr4, frame.slot_64))[1] + 1;
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
        }
        if (node_ptr == 0)
        {
          label_19:
          GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) owner_ptr)));

        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_8);
            GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
              goto label_19;
            }
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) ((void *) owner_ptr)));
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr4, frame.slot_64)));
          }
        }
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_ptr4, frame.slot_64);
      }
      if ((owner_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_4), GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_3, GT_LOAD_P(Vtable_003c3ed8_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr, 0);
        }
      }
      if (((void *) (((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_dc) + (-0xc))))) == gen_arru8_00571298)
      {
        state = (u8) object->u8_7c;
      }
      else
      {
        if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_dc) + (-4))), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_dc) + (-0xc))), &frame.slot_f0);
          state = (u8) object->u8_7c;
        }
        else
        {
          state = (u8) object->u8_7c;
        }
      }
      if (state != '\0')
        goto label_2;
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
      if (object_ptr == 0)
        goto label_2;
      owner_ptr = (void *) GT_LOAD_P(void, object->voidptr_84);
      goto label_9;
    }
    if (object_ptr != ((void *) ((__INTPTR_TYPE__) 0xbc)))
      goto label_2;
    if ((*((s32 *) (GT_LOAD_P(void, object->voidptr_8) + 0xa8))) == 0)
    {
      object->s32_90 = *((s32 *) (GT_LOAD_P(void, object->voidptr_8) + 0xb8));
      aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 8);
      FUN_0038fcd8(&frame.slot_d4, GT_LOAD_P(void, gen_ptr_004dd288), &frame.slot_e6);
      FUN_003c328c(&frame.slot_ac, aux_ptr, &frame.slot_d4, object->s32_90, 0x80);
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[1] + 1;
      }
      object->s32_94 = frame.slot_ac;
      record_ptr = (void *) (((Arg0Object_ce18cd *) ((void *) object + 0x98)));
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8) != GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, object->ptr_98))
      {
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8) == 0)
        {
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[1] + 1;
          node_ptr = (void *) GT_LOAD_P(Vtable_003c3ed8_ptr3, record_ptr->ptr_0);
        }
        if (node_ptr == 0)
        {
          label_20:
          GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8)));

        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, node_ptr->ptr_8);
            GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
              goto label_20;
            }
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8)));
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_003c3ed8_ptr3 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8)));
          }
        }
      }
      if ((GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8) != 0) && ((object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[1], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1))))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_obj2, ((LocalView_p2r9s_b15_00_003c3ed8_obj2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8));
        object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[2]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))[2], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1)))));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_obj2, ((LocalView_p2r9s_b15_00_003c3ed8_obj2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_a8));
        }
      }
      FUN_003aac80(&frame.slot_a8);
      if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d4), gen_arru8_00571298))
      {
        thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003c3ed8_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_d4) + (-0xc))), &frame.slot_ee);
      }
      owner_ptr->s32_0 = 0xcd;
      FUN_002bc448(object, object->s32_94, object->s32_90, frame.slot_7c);
      goto label_2;
    }
  }
  label_2:
  if ((GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78) != 0) && ((object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78))[1], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1))))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_obj3, ((LocalView_p2r9s_b15_00_003c3ed8_obj3 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78));
    object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78))[2], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1)))));
    if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003c3ed8_2, GT_LOAD_P(Vtable_003c3ed8_obj3, ((LocalView_p2r9s_b15_00_003c3ed8_obj3 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b15_00_003c3ed8_tmp2, frame.slot_78));
    }
  }

  return;
}
