/* GT PSP EBOOT 0x003ccc84 - leaf helper */
#include "p2r9s_b15_00.h"
void fn_str_coursedata_003ccc84(Arg0Object_1f2b03 *object)
{
  Frame_003ccc84 frame;
  s8 state;
  void *aux_ptr;
  LocalView_p2r9s_b15_00_003ccc84_ptr *object_ptr;
  LocalView_p2r9s_b15_00_003ccc84_tmp2 *item_ptr;
  LocalView_p2r9s_b15_00_003ccc84_tmp3 *node_ptr;
  void *cursor;
  void *scan_ptr;
  void *walk_ptr;
  LocalView_p2r9s_b15_00_003ccc84_ptr2 *record_ptr;
  LocalView_p2r9s_b15_00_003ccc84_ptr3 *owner_ptr;
  LocalView_p2r9s_b15_00_003ccc84_ptr4 *target_ptr;
  LocalView_p2r9s_b15_00_003ccc84_ptr5 *slot_ptr;
  u8 *object_bytes = (u8 *) object;
  object_ptr = (void *) (&object->ptr_4);
  FUN_003cc310(frame.slot_74, object);
  GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_object, object->ptr_0)->ptr_c)(object, 0);
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, object->ptr_4);
  if (node_ptr == ((void *) ((__INTPTR_TYPE__) 0x9c)))
  {
    slot_ptr = (void *) (&object->ptr_84);
    aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
    FUN_0038fcd8(&frame.slot_cc, GT_LOAD_P(void, gen_ptr_004dd294), &frame.slot_e4);
    FUN_003bd7c8(frame.slot_4c, aux_ptr, &frame.slot_cc);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_44);
    object->u8_7c = frame.slot_4c[0];
    object->s32_80 = frame.slot_48;
    if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_44) != GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84))
    {
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_44) == 0)
      {
        target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
      }
      else
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_44))[1] + 1;
        target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
      }
      if (target_ptr == 0)
      {
        label_1:
        GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) record_ptr);

      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_4);
        GT_STORE_P(target_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1)));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_8)(target_ptr);
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_8);
          GT_STORE_P(target_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_c)(target_ptr);
            goto label_1;
          }
          GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) record_ptr);
        }
        else
        {
          GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_44));
        }
      }
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_44);
    }
    if ((record_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
      if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
      }
    }
    if (((void *) (((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_cc) + (-0xc))))) == gen_arru8_00571298)
    {
      state = (u8) object->u8_7c;
    }
    else
    {
      if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_cc) + (-4))), 0xffffffff) < 1)
      {
        thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_cc) + (-0xc))), &frame.slot_ec);
        state = (u8) object->u8_7c;
      }
      else
      {
        state = (u8) object->u8_7c;
      }
    }
    if (state != '\0')
      goto label_2;
    node_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
    if (node_ptr == 0)
      goto label_2;
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84);
    label_3:
    if (record_ptr != 0)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4)) + 1));
    }

    GT_STORE_P(object->ptr_88 , (void *) ((void *) node_ptr));
    slot_ptr = (LocalView_p2r9s_b15_00_003ccc84_ptr5 *) (object_bytes + 140);
    if (record_ptr != ((void *) (__INTPTR_TYPE__) *(u8 *) (void *) (((u8 *) object) + 0x8c)))
    {
      if (record_ptr == 0)
      {
        target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4)) + 1));
        target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
      }
      if (target_ptr == 0)
      {
        label_4:
        GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) record_ptr);

      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_4);
        GT_STORE_P(target_ptr->ptr_4 , (LocalView_p2r9s_b15_00_003ccc84_tmp3 *) (((u8 *) node_ptr) + (-1)));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_8)(target_ptr);
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_8);
          GT_STORE_P(target_ptr->ptr_8 , (LocalView_p2r9s_b15_00_003ccc84_tmp3 *) (((u8 *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_c)(target_ptr);
            goto label_4;
          }
          GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) record_ptr);
        }
        else
        {
          GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) record_ptr);
        }
      }
    }
    if (record_ptr == 0)
    {
      label_5:
      node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);

    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9s_b15_00_003ccc84_tmp3 *) (((u8 *) node_ptr) + (-1)));
      if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9s_b15_00_003ccc84_tmp3 *) (((u8 *) node_ptr) + (-1)));
        label_6:
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
          goto label_5;
        }

        node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
    }
    label_7:
    if (GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_1, node_ptr->ptr_48)->s32_74 == 0)
    {
      aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
      FUN_0038fcd8(&frame.slot_d0, GT_LOAD_P(void, gen_ptr_004dd290), &frame.slot_e5);
      FUN_003bd7c8(frame.slot_58, aux_ptr, &frame.slot_d0);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_50);
      object->u8_7c = frame.slot_58[0];
      slot_ptr = (LocalView_p2r9s_b15_00_003ccc84_ptr5 *) (object_bytes + 132);
      object->s32_80 = frame.slot_54;
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_50) != GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84))
      {
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_50) == 0)
        {
          target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_50))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_50))[1] + 1;
          target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
        }
        if (target_ptr == 0)
        {
          label_8:
          GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) record_ptr);

        }
        else
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_4);
          GT_STORE_P(target_ptr->ptr_4 , (LocalView_p2r9s_b15_00_003ccc84_tmp3 *) (((u8 *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_8)(target_ptr);
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_8);
            GT_STORE_P(target_ptr->ptr_8 , (LocalView_p2r9s_b15_00_003ccc84_tmp3 *) (((u8 *) node_ptr) + (-1)));
            if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_c)(target_ptr);
              goto label_8;
            }
            GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) ((void *) record_ptr));
          }
          else
          {
            GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_50));
          }
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_50);
      }
      if ((record_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
        }
      }
      if (((void *) (((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d0) + (-0xc))))) == gen_arru8_00571298)
      {
        state = (u8) object->u8_7c;
      }
      else
      {
        if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d0) + (-4))), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d0) + (-0xc))), &frame.slot_ed);
          state = (u8) object->u8_7c;
        }
        else
        {
          state = (u8) object->u8_7c;
        }
      }
      if (state != '\0')
      {
        aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
        FUN_003c3744(&frame.slot_9c, aux_ptr, gen_tbl_004dd290);
        object->s32_9c = frame.slot_9c;
        FUN_003aaf98(((Arg0Object_1f2b03 *) ((void *) object + 0xa0)), &frame.slot_98);
        if ((GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98) != 0) && ((node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98))[1], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1))))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj1, ((LocalView_p2r9s_b15_00_003ccc84_obj1 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98));
          node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98))[2]);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98))[2], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj1, ((LocalView_p2r9s_b15_00_003ccc84_obj1 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_98));
          }
        }
        FUN_002bc4b4(object, 0, ((Arg0Object_1f2b03 *) ((void *) object + 0x5c)), 1, 0);
        GT_STORE_P(object_ptr->ptr_0 , (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) 0xbc));
        GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_object, object->ptr_0)->ptr_c)(object, frame.slot_74);
        GT_LOAD_FN(Vcall_003ccc84_2, GT_LOAD_P(Vtable_003ccc84_obj2, ((LocalView_p2r9s_b15_00_003ccc84_obj2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_2, object->ptr_8)))->ptr_0)->ptr_8)(((LocalView_p2r9s_b15_00_003ccc84_obj2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_2, object->ptr_8))));
        goto label_2;
      }
      node_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
      if (node_ptr == 0)
      {
        GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_object, object->ptr_0)->ptr_c)(object, frame.slot_74);
        GT_STORE_P(object_ptr->ptr_0 , (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) ((s32) 0xe7)));
        aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
        FUN_0038fcd8(&frame.slot_d8, GT_LOAD_P(void, gen_ptr_004dd294), &frame.slot_e7);
        GT_STORE_P(frame.slot_b4 , (void *) ((GenCode ) ((__INTPTR_TYPE__) fn_str_coursedata_003ccc84)));
        frame.slot_b0 = 0;
        FUN_003cc978(aux_ptr, &frame.slot_d8, &frame.slot_b4, object);
        if (((void *) (((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d8) + (-0xc))))) == gen_arru8_00571298)
        {
        }
        else
        {
          if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d8) + (-4))), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d8) + (-0xc))), &frame.slot_ef);
          }
          else
          {
          }
        }
        goto label_2;
      }
      GT_STORE_P(frame.slot_b8 , (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84));
      label_9:
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8))[1] + 1;
      }

      GT_STORE_P(object->ptr_94 , (void *) ((void *) node_ptr));
      GT_STORE_P(frame.slot_bc , (void *) node_ptr);
      FUN_003aaf98(((Arg0Object_1f2b03 *) ((void *) object + 0x98)), &frame.slot_b8);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8);
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8) == 0)
      {
        node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
      else
      {
        node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8))[1]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8))[1], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj3, ((LocalView_p2r9s_b15_00_003ccc84_obj3 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_b8));
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
          else
          {
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
        }
        else
        {
          node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
        }
      }
    }

    label_10:
    item_ptr = (void *) GT_LOAD_P(void, object->voidptr_94);

    owner_ptr = (void *) GT_LOAD_P(void, object->voidptr_38);
    if (item_ptr == 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_1, node_ptr->ptr_48)->voidptr_74);
      owner_ptr->u32_4 = 0;
      GT_STORE_P(owner_ptr->ptr_0 , (void *) ((void *) aux_ptr));
    }
    else
    {
      GT_STORE_P(owner_ptr->ptr_4 , (void *) ((void *) item_ptr));
      owner_ptr->u32_0 = 0;
    }
    owner_ptr->u32_8 = object->s32_94;
    FUN_003aaf98(((void *) owner_ptr) + 0xc, ((Arg0Object_1f2b03 *) ((void *) object + 0x98)));
    owner_ptr->u32_20 = object->s32_88;
    FUN_003aaf98(((void *) owner_ptr) + 0x24, ((Arg0Object_1f2b03 *) ((void *) object + 0x8c)));
  }
  else
  {
    if (((s32) (__INTPTR_TYPE__) node_ptr) < 0x9d)
    {
      if (node_ptr == 0)
      {
        aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
        FUN_0038fcd8(&frame.slot_c0, GT_LOAD_P(void, gen_ptr_004dd294), frame.slot_e0);
        FUN_003bd7c8(frame.slot_40, aux_ptr, &frame.slot_c0);
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_38);
        object->u8_7c = frame.slot_40[0];
        slot_ptr = (void *) (((Arg0Object_1f2b03 *) ((void *) object + 0x84)));
        object->s32_80 = frame.slot_3c;
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_38) != GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84))
        {
          if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_38) == 0)
          {
            target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
          }
          else
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_38))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_38))[1] + 1;
            target_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
          }
          if (target_ptr == 0)
          {
            label_11:
            GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) ((void *) record_ptr));

          }
          else
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_4);
            GT_STORE_P(target_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1)));
            if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_8)(target_ptr);
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, target_ptr->ptr_8);
              GT_STORE_P(target_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
              if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr4, target_ptr->ptr_0)->ptr_c)(target_ptr);
                goto label_11;
              }
              GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) ((void *) record_ptr));
            }
            else
            {
              GT_STORE_P(slot_ptr->ptr_0 , (Vtable_003ccc84_ptr5 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_38));
            }
          }
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_38);
        }
        if ((record_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
          }
        }
        if (((void *) (((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c0) + (-0xc))))) == gen_arru8_00571298)
        {
          state = (u8) object->u8_7c;
        }
        else
        {
          if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c0) + (-4))), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c0) + (-0xc))), &frame.slot_e9);
            state = (u8) object->u8_7c;
          }
          else
          {
            state = (u8) object->u8_7c;
          }
        }
        if (state != '\0')
        {
          aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
          FUN_003c3744(&frame.slot_7c, aux_ptr, gen_tbl_004dd294);
          object->s32_9c = frame.slot_7c;
          FUN_003aaf98(((Arg0Object_1f2b03 *) ((void *) object + 0xa0)), &frame.slot_78);
          if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78) == 0)
          {
            label_12:
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_38);

          }
          else
          {
            node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78))[1]);
            GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78))[1], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
            if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj4, ((LocalView_p2r9s_b15_00_003ccc84_obj4 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78));
              node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78))[2]);
              GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78))[2], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
              if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj4, ((LocalView_p2r9s_b15_00_003ccc84_obj4 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_78));
                goto label_12;
              }
              node_ptr = (void *) GT_LOAD_P(void, object->voidptr_38);
            }
            else
            {
              node_ptr = (void *) GT_LOAD_P(void, object->voidptr_38);
            }
          }
          aux_ptr = (void *) FUN_91c7_0015e4ec(((void *) node_ptr) + 0x10);
          FUN_0038fcd8(&frame.slot_c4, GT_LOAD_P(void, gen_ptr_004dd294), &frame.slot_e1);
          FUN_003c3948(&frame.slot_84, aux_ptr, &frame.slot_c4, &frame.slot_e2, 0x10);
          object->s32_88 = frame.slot_84;
          FUN_003aaf98(((Arg0Object_1f2b03 *) ((void *) object + 0x8c)), &frame.slot_80);
          if ((GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80) != 0) && ((node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80))[1], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1))))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj5, ((LocalView_p2r9s_b15_00_003ccc84_obj5 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80));
            node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80))[2]);
            GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80))[2], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
            if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj5, ((LocalView_p2r9s_b15_00_003ccc84_obj5 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_80));
            }
          }
          if (((void *) (((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c4) + (-0xc))))) == gen_arru8_00571298)
          {
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
          else
          {
            if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c4) + (-4))), 0xffffffff) < 1)
            {
              thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c4) + (-0xc))), &frame.slot_ea);
              node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
            }
            else
            {
              node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
            }
          }
          FUN_002bc32c(object, ((Arg0Object_1f2b03 *) ((void *) object + 0x3c)), node_ptr, 0x110);
          GT_STORE_P(object_ptr->ptr_0 , (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) 0x69));
          FUN_002bc388(object, frame.slot_74);
          goto label_2;
        }
        node_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
        if (node_ptr == 0)
        {
          GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_object, object->ptr_0)->ptr_c)(object, frame.slot_74);
          GT_STORE_P(object_ptr->ptr_0 , (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) 0x9c));
          aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
          FUN_0038fcd8(&frame.slot_c8, GT_LOAD_P(void, gen_ptr_004dd294), &frame.slot_e3);
          GT_STORE_P(frame.slot_94 , (void *) ((GenCode ) ((__INTPTR_TYPE__) fn_str_coursedata_003ccc84)));
          frame.slot_90 = 0;
          FUN_003cc978(aux_ptr, &frame.slot_c8, &frame.slot_94, object);
          if (((void *) (((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c8) + (-0xc))))) == gen_arru8_00571298)
          {
          }
          else
          {
            if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c8) + (-4))), 0xffffffff) < 1)
            {
              thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_c8) + (-0xc))), &frame.slot_eb);
            }
            else
            {
            }
          }
          goto label_2;
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84);
        goto label_3;
      }
      if (node_ptr != ((void *) ((__INTPTR_TYPE__) 0x69)))
      {
        goto label_2;
      }
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, object->ptr_18);
      if (node_ptr == 0)
      {
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_2, object->ptr_8)->s32_a8 != 0)
          goto label_2;
        FUN_00101d18(object->s32_88);
        FUN_001021d0(gt_ptr_from_u32((u32)object->s32_88));
        record_ptr = (void *) GT_LOAD_P(void, object->voidptr_a0);
        object->s32_9c = 0;
        object->s32_a0 = 0;
        if (record_ptr != 0)
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4);
          GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (((u8 *) node_ptr) + (-1)));
            goto label_6;
          }
          node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          goto label_7;
        }
        goto label_5;
      }
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14)->s16_2 == 1)
      {
        object_ptr = (void *) FUN_0015e4f4(object->s32_38 + 0x10);
        if (GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0) == 0)
        {
          GT_STORE_P(frame.slot_6c , 0);
          GT_STORE_P(frame.slot_68 , 0);
          label_13:
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14);

        }
        else
        {
          item_ptr = (void *) FUN_0015e5e0(GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0), GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14)->u32_c, GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14)->u32_4);
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, object_ptr->ptr_4);
          walk_ptr = (void *) GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0);
          if (record_ptr != 0)
          {
            GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4)) + 1));
            object_ptr = (void *) (((u8 *) record_ptr) + 4);
            GT_STORE_P(object_ptr->ptr_0 , (void *) (GT_LOAD_P(u8, object_ptr->ptr_0) + 1));
            GT_STORE_P(object_ptr->ptr_0 , (void *) (GT_LOAD_P(u8, object_ptr->ptr_0) + 1));
          }
          GT_STORE_P(frame.slot_6c , (void *) item_ptr);
          GT_STORE_P(frame.slot_68 , (void *) FUN_0035e344(0x18));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[1], (void *) ((void *) ((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((__INTPTR_TYPE__) 1))));
          GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68)->ptr_0 , (void *) gen_tbl_004befa8);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[2], (void *) ((void *) ((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((__INTPTR_TYPE__) 1))));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[3], (void *) ((void *) ((void *) item_ptr)));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[4], (void *) ((void *) ((void *) walk_ptr)));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[5], (void *) ((void *) ((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((__INTPTR_TYPE__) ((s32) ((__INTPTR_TYPE__) record_ptr))))));
          if (record_ptr != 0)
          {
            GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4)) + 1));
            cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
              cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
              if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
              }
            }
          }
          if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68) == 0)
          {
            FUN_0015e64c(walk_ptr, item_ptr);
          }
          if ((record_ptr != 0) && ((walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (walk_ptr + (-1))), walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
          {
            GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, item_ptr);
            walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (walk_ptr + (-1)));
            if (walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, item_ptr);
            }
          }
          FUN_0038a380(&frame.slot_68, item_ptr, item_ptr);
          if (record_ptr == 0)
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14);
          }
          else
          {
            item_ptr = (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
              item_ptr = (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
              if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
                goto label_13;
              }
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14);
            }
            else
            {
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14);
            }
          }
        }
        GT_STORE_P(item_ptr->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_6c));
        item_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, item_ptr->ptr_11c);
        if (object_ptr == GT_LOAD_P(void, item_ptr->voidptr_120))
        {
          fn_str_vector_m_insert_aux_b23f_003bc9ec(((void *) item_ptr) + 0x118, GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, item_ptr->ptr_11c), &frame.slot_6c);
        }
        else
        {
          walk_ptr = 0;
          if (object_ptr != 0)
          {
            GT_STORE_P(object_ptr->ptr_0 , (void *) ((Vtable_003ccc84_ptr *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_6c)));
            GT_STORE_P(object_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68));
            if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68) != 0)
            {
              ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[1] + 1;
            }
            walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, item_ptr->ptr_11c);
          }
          GT_STORE_P(item_ptr->ptr_11c , (void *) (walk_ptr + 8));
        }
        FUN_002bc584(object, GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14)->u32_8, 1);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68);
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68) == 0)
          goto label_14;
        node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[1]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))[1], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj6, ((LocalView_p2r9s_b15_00_003ccc84_obj6 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_68));
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          }
          else
          {
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          }
        }
        else
        {
          node_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
        }
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
        object_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
        walk_ptr = (void *) GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0);
        aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14) + 0xc)))));
        if (walk_ptr == 0)
        {
          frame.slot_8c = 0;
          GT_STORE_P(frame.slot_88 , 0);
        }
        else
        {
          FUN_00330888(walk_ptr + 0x6c);
          cursor = (void *) FUN_00328b18(walk_ptr + 8, aux_ptr, 0x80);
          FUN_00330b24(walk_ptr + 0x6c);
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, object_ptr->ptr_4);
          walk_ptr = (void *) GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0);
          if (record_ptr != 0)
          {
            GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4)) + 1));
            object_ptr = (void *) (((u8 *) record_ptr) + 4);
            GT_STORE_P(object_ptr->ptr_0 , (void *) (GT_LOAD_P(u8, object_ptr->ptr_0) + 1));
            GT_STORE_P(object_ptr->ptr_0 , (void *) (GT_LOAD_P(u8, object_ptr->ptr_0) + 1));
          }
          frame.slot_8c = (s32) ((__INTPTR_TYPE__) cursor);
          GT_STORE_P(frame.slot_88 , (void *) FUN_0035e344(0x18));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[1], (void *) ((void *) ((LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) 1))));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[0], (void *) gen_tbl_004bef90);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[2], (void *) ((void *) ((LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) 1))));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[3], (void *) ((void *) ((void *) cursor)));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[4], (void *) ((void *) ((void *) walk_ptr)));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[5], (void *) ((void *) ((LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) ((s32) ((__INTPTR_TYPE__) record_ptr))))));
          if (record_ptr != 0)
          {
            GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4)) + 1));
            scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
            if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
              if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
              }
            }
          }
          if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88) == 0)
          {
            FUN_003b93b4(walk_ptr, cursor);
          }
          if ((record_ptr != 0) && ((walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (walk_ptr + (-1))), walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
          {
            GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
            walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (walk_ptr + (-1)));
            if (walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
            }
          }
          FUN_0038a380(&frame.slot_88, cursor, cursor);
          if ((record_ptr != 0) && ((walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (walk_ptr + (-1))), walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
          {
            GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
            walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (void *) (walk_ptr + (-1)));
            if (walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
            }
          }
        }
        item_ptr->s32_110 = frame.slot_8c;
        FUN_003aaf98((u8 *) item_ptr + 0x114, &frame.slot_88);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88);
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88) == 0)
        {
          label_15:
          item_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);

        }
        else
        {
          item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[1]);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1)))));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj7, ((LocalView_p2r9s_b15_00_003ccc84_obj7 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, frame.slot_88));
            item_ptr = (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, object_ptr->ptr_8);
            GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
              goto label_15;
            }
            item_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
        }
        *((u32 *) (((LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14) + 8)))) = item_ptr->u32_110;
        FUN_002bc584(object, *((u32 *) (((LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, node_ptr->ptr_14) + 8)))), 0);
        label_14:
        node_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);

      }
      GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_object, object->ptr_0)->ptr_c)(object, frame.slot_74);
      goto label_2;
    }
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) 0xcd)))
    {
      if ((*((s32 *) (((LocalView_p2r9s_b15_00_NestedView_003ccc84_2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_2, object->ptr_8) + 0xa8))))) != 0)
        goto label_2;
      FUN_000fd53c(object->s32_94);
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_a0);
      object->s32_9c = 0;
      object->s32_a0 = 0;
      if (object_ptr == 0)
      {
        node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, object_ptr->ptr_4);
        GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1)));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, object_ptr->ptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
          else
          {
            node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
          }
        }
        else
        {
          node_ptr = (void *) GT_LOAD_P(void, object->voidptr_88);
        }
      }
      goto label_10;
    }
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) ((s32) 0xe7))))
    {
      record_ptr = (void *) (((Arg0Object_1f2b03 *) ((void *) object + 0x84)));
      aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
      FUN_0038fcd8(&frame.slot_dc, GT_LOAD_P(void, gen_ptr_004dd290), &frame.slot_e8);
      FUN_003bd7c8(frame.slot_64, aux_ptr, &frame.slot_dc);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, frame.slot_5c);
      object->u8_7c = frame.slot_64[0];
      object->s32_80 = frame.slot_60;
      if (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, frame.slot_5c)) != ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84)))
      {
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, frame.slot_5c) == 0)
        {
          slot_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, frame.slot_5c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, frame.slot_5c))[1] + 1;
          slot_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
        }
        if (slot_ptr == 0)
        {
          label_16:
          GT_STORE_P(record_ptr->ptr_0 , (Vtable_003ccc84_ptr2 *) ((void *) object_ptr));

        }
        else
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, slot_ptr->ptr_4);
          GT_STORE_P(slot_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr);
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, slot_ptr->ptr_8);
            GT_STORE_P(slot_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
            if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr);
              goto label_16;
            }
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003ccc84_ptr2 *) ((void *) object_ptr));
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003ccc84_ptr2 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, frame.slot_5c));
          }
        }
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr, frame.slot_5c);
      }
      if ((object_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      if (((void *) (((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_dc) + (-0xc))))) == gen_arru8_00571298)
      {
        state = (u8) object->u8_7c;
      }
      else
      {
        if (gt_gen_xadd_0035c804(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_dc) + (-4))), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_dc) + (-0xc))), &frame.slot_f0);
          state = (u8) object->u8_7c;
        }
        else
        {
          state = (u8) object->u8_7c;
        }
      }
      if (state != '\0')
        goto label_2;
      node_ptr = (void *) GT_LOAD_P(void, object->voidptr_80);
      if (node_ptr == 0)
        goto label_2;
      GT_STORE_P(frame.slot_b8 , (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, object->ptr_84));
      goto label_9;
    }
    if (node_ptr != ((void *) ((__INTPTR_TYPE__) 0xbc)))
      goto label_2;
    if ((*((s32 *) (((LocalView_p2r9s_b15_00_NestedView_003ccc84_2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_2, object->ptr_8) + 0xa8))))) == 0)
    {
      object->s32_90 = *((s32 *) (((LocalView_p2r9s_b15_00_NestedView_003ccc84_2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_NestedView_003ccc84_2, object->ptr_8) + 0xb8))));
      aux_ptr = (void *) FUN_0015e4ec(object->s32_38 + 0x10);
      FUN_0038fcd8(&frame.slot_d4, GT_LOAD_P(void, gen_ptr_004dd290), &frame.slot_e6);
      FUN_003c328c(&frame.slot_ac, aux_ptr, &frame.slot_d4, object->s32_90, 0x80);
      GT_STORE_P(frame.slot_a0 , (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_a8));
      frame.slot_a4 = frame.slot_ac;
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_a8) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_a8))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_a8))[1] + 1;
      }
      object->s32_94 = frame.slot_ac;
      FUN_003aaf98(((Arg0Object_1f2b03 *) ((void *) object + 0x98)), &frame.slot_a0);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_a0);
      if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_a0) == 0)
      {
        label_17:
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_a8);

      }
      else
      {
        node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_a0))[1]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_a0))[1], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj8, ((LocalView_p2r9s_b15_00_003ccc84_obj8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_a0))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_a0));
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
          if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
            goto label_17;
          }
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_a8);
        }
        else
        {
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_ptr2, frame.slot_a8);
        }
      }
      if ((record_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp2, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
        if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003ccc84_3, GT_LOAD_P(Vtable_003ccc84_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
        }
      }
      if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d4), gen_arru8_00571298))
      {
        thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ccc84_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_d4) + (-0xc))), &frame.slot_ee);
      }
      GT_STORE_P(object_ptr->ptr_0 , (LocalView_p2r9s_b15_00_003ccc84_tmp2 *) ((__INTPTR_TYPE__) 0xcd));
      FUN_002bc448(object, object->s32_94, object->s32_90, frame.slot_74);
      goto label_2;
    }
  }
  label_2:
  if ((GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70) != 0) && ((node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70))[1], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1))))), node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj9, ((LocalView_p2r9s_b15_00_003ccc84_obj9 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70));
    node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70))[2], (void *) ((void *) ((void *) (((void *) node_ptr) + (-1)))));
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003ccc84_1, GT_LOAD_P(Vtable_003ccc84_obj9, ((LocalView_p2r9s_b15_00_003ccc84_obj9 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b15_00_003ccc84_tmp3, frame.slot_70));
    }
  }

  return;
}
