/* GT PSP EBOOT 0x003ca37c - leaf helper */
#include "p2r9s_b15_00.h"
LocalView_p2r9s_b15_00_003ca37c_ptr4 *p2r9s_p2r9s_b15_00_003ca37c(Arg0Object_3e5fcb *object, Arg1Object_a8dd4c *object2)
{
  Frame_003ca37c frame;
  u32 word;
  s8 *aux_ptr;
  LocalView_p2r9s_b15_00_003ca37c_tmp2 *object_ptr;
  u32 offset;
  u32 delta;
  u32 *temp_ptr;
  LocalView_p2r9s_b15_00_003ca37c_ptr3 *item_ptr;
  s8 value;
  LocalView_p2r9s_b15_00_003ca37c_ptr4 *node_ptr;
  void *call_ptr;
  LocalView_p2r9s_b15_00_003ca37c_ptr5 *record_ptr;
  s32 distance;
  LocalView_p2r9s_b15_00_003ca37c_tmp7 *owner_ptr;
  s32 stride;
  LocalView_p2r9s_b15_00_003ca37c_ptr6 *target_ptr;
  node_ptr = (void *) (&object->u8_1);
  frame.slot_58 = -1;
  GT_STORE_P(frame.slot_54 , (void *) gen_arru8_005712a4);
  GT_STORE_P(frame.slot_50 , 0);
  GT_STORE_P(frame.slot_4c , 0);
  frame.slot_48 = 0;
  frame.slot_44 = 0;
  if ((((object->u8_0 == 'S') && ((node_ptr = (void *) (&object->u8_2), object->u8_1 == 'D'))) && ((node_ptr = (void *) (&object->u8_3), object->u8_2 == 'E'))) && ((node_ptr = (void *) (&object->s32_4), object->u8_3 == 'F')))
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, object->ptr_8);
    frame.slot_58 = object->s32_4;
    target_ptr = ((void *) object) + 0xc;
    owner_ptr = 0;
    FUN_003b9380(&frame.slot_bc, object_ptr, 0, &frame.slot_df);
    if (object_ptr != 0)
    {
      do
      {
        if ((*((s32 *) (((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_bc) + (-4)))))) < 0)
        {
          value = (s8) target_ptr->u32_0;
        }
        else
        {
          FUN_003abf30(&frame.slot_bc);
          value = (s8) target_ptr->u32_0;
        }
        aux_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) owner_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_bc)))));
        owner_ptr = (LocalView_p2r9s_b15_00_003ca37c_tmp7 *) (((u8 *) owner_ptr) + 1);
        *aux_ptr = value;
        target_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr6 *) (((u8 *) target_ptr) + 1);
      }
      while (((void *) object_ptr) != owner_ptr);
    }
    FUN_003917d8(&frame.slot_54, &frame.slot_bc);
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_bc), gen_arru8_00571298))
    {
      thunk_FUN_00331254(((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_bc) + (-0xc))), &frame.slot_e0);
    }
    object_ptr = (LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50))) >> 2));
    delta = target_ptr->u32_0;
    frame.slot_5c = 0xffffffff;
    node_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr4 *) (((u8 *) target_ptr) + 4);
    GT_STORE_P(frame.slot_6c , (void *) gen_arru8_005712a4);
    frame.slot_68 = 0;
    frame.slot_64 = 0;
    frame.slot_60 = 0;
    if (delta < ((u32) (((s32) ((__INTPTR_TYPE__) object_ptr)) * (-0x33333333))))
    {
      FUN_003bb46c(&frame.slot_50, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50)) + (delta * 0x14)), GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c));
    }
    else
    {
      fn_str_vector_m_fill_insert_003bbaac(&frame.slot_50, GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c), delta + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x33333333), &frame.slot_6c);
    }
    FUN_003babe4(frame.slot_68, frame.slot_64, &frame.slot_e1);
    if (frame.slot_68 != 0)
    {
      FUN_00331254((s32) ((__INTPTR_TYPE__) frame.slot_68));
    }
    record_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_6c)) + (-0xc));
    if ((((void *) record_ptr) != gen_arru32_00571298) && ((object_ptr = (void *) FUN_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_6c)) + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
    {
      thunk_FUN_00331254(record_ptr, &frame.slot_e2);
    }
    if (((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c)) != GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50))
    {
      frame.slot_40 = 0x10000;
      value = target_ptr->s8_7;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50);
      while (1)
      {
        owner_ptr = (LocalView_p2r9s_b15_00_003ca37c_tmp7 *) ((__INTPTR_TYPE__) ((((u32) ((u16) ((((u32) (((u32) value) & 255)) << 8) | (((u32) node_ptr->s8_2) & 255)))) << 16) | ((u16) ((s16) node_ptr->u32_0))));
        target_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr6 *) (((u8 *) node_ptr) + 4);
        FUN_003b9380(&frame.slot_c0, owner_ptr, 0, &frame.slot_e3);
        if (owner_ptr != 0)
        {
          distance = 0;
          do
          {
            if ((*((s32 *) (((LocalView_p2r9s_b15_00_003ca37c_tmp7 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp7, frame.slot_c0) + (-4)))))) < 0)
            {
              value = (s8) target_ptr->u32_0;
            }
            else
            {
              FUN_003abf30(&frame.slot_c0);
              value = (s8) target_ptr->u32_0;
            }
            aux_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp7, frame.slot_c0)) + distance);
            distance = distance + 1;
            *aux_ptr = value;
            target_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr6 *) (((u8 *) target_ptr) + 1);
          }
          while (((u32) ((__UINTPTR_TYPE__) owner_ptr)) != ((u32) distance));
        }
        FUN_003917d8(object_ptr, &frame.slot_c0);
        record_ptr = (void *) (((LocalView_p2r9s_b15_00_003ca37c_tmp7 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp7, frame.slot_c0) + (-0xc))));
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp7, frame.slot_c0), gen_arru32_00571298))
        {
          thunk_FUN_00331254(record_ptr, &frame.slot_e4);
        }
        object_ptr->s32_10 = frame.slot_40;
        frame.slot_40 = frame.slot_40 + 1;
        delta = target_ptr->u32_0;
        GT_STORE_P(frame.slot_7c , (void *) gen_arru8_005712a4);
        frame.slot_78 = 0;
        frame.slot_74 = 0;
        frame.slot_70 = 0;
        offset = (object_ptr->s32_8 - object_ptr->s32_4) >> 4;
        node_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr4 *) (((u8 *) target_ptr) + 4);
        if (delta < offset)
        {
          FUN_003ba774((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) (((u8 *) object_ptr) + 4), object_ptr->s32_4 + (delta * 0x10), object_ptr->u32_8);
        }
        else
        {
          fn_str_vector_m_fill_insert_003bb0d0((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) (((u8 *) object_ptr) + 4), object_ptr->u32_8, delta - offset, &frame.slot_7c);
        }
        record_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp7, frame.slot_7c)) + (-0xc));
        if (((void *) record_ptr) == gen_arru32_00571298)
        {
          owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
        }
        else
        {
          if (gt_gen_xadd_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp7, frame.slot_7c)) + (-4), 0xffffffff) < 1)
          {
            thunk_FUN_00331254(record_ptr, &frame.slot_e5);
            owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
          }
          else
          {
            owner_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
          }
        }
        if (GT_LOAD_P(void, object_ptr->voidptr_8) != owner_ptr)
        {
          value = target_ptr->s8_7;
          while (1)
          {
            distance = (((u32) ((u16) ((((u32) (((u32) value) & 255)) << 8) | (((u32) node_ptr->s8_2) & 255)))) << 16) | ((u16) ((s16) node_ptr->u32_0));
            target_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr6 *) (((u8 *) node_ptr) + 4);
            FUN_7b21_003b9380(&frame.slot_c4, distance, 0, &frame.slot_e6);
            if (0 < distance)
            {
              stride = 0;
              do
              {
                if ((*((s32 *) (((LocalView_p2r9s_b15_00_003ca37c_ptr5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_c4) + (-4)))))) < 0)
                {
                  value = (s8) target_ptr->u32_0;
                }
                else
                {
                  FUN_003abf30(&frame.slot_c4);
                  value = (s8) target_ptr->u32_0;
                }
                aux_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_c4)) + stride);
                stride = stride + 1;
                *aux_ptr = value;
                target_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr6 *) (((u8 *) target_ptr) + 1);
              }
              while (distance != stride);
            }
            FUN_003917d8(owner_ptr, &frame.slot_c4);
            record_ptr = ((LocalView_p2r9s_b15_00_003ca37c_ptr5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_c4) + (-0xc)));
            if (((void *) record_ptr) == gen_arru32_00571298)
            {
              distance = (s32) target_ptr->s8_3;
            }
            else
            {
              distance = FUN_9ed2_0035c804(((LocalView_p2r9s_b15_00_003ca37c_ptr5 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_c4) + (-4))), 0xffffffff);
              if (distance < 1)
              {
                thunk_FUN_00331254(record_ptr, &frame.slot_e7);
                distance = (s32) target_ptr->s8_3;
              }
              else
              {
                distance = (s32) target_ptr->s8_3;
              }
            }
            delta = (((distance << 8) | ((u32) target_ptr->u8_2)) << 0x10) | ((u32) ((u16) target_ptr->u32_0));
            owner_ptr->u32_4 = delta;
            node_ptr = (LocalView_p2r9s_b15_00_003ca37c_ptr4 *) (((u8 *) target_ptr) + 4);
            if (delta == 2)
            {
              owner_ptr->u32_8 = target_ptr->u32_4;
              node_ptr = (void *) (((u8 *) target_ptr) + 12);
              owner_ptr->u32_c = target_ptr->u32_8;
            }
            owner_ptr = (void *) (((u8 *) owner_ptr) + 0x10);
            if (GT_LOAD_P(void, object_ptr->voidptr_8) == owner_ptr)
              break;
            value = node_ptr->s8_3;
          }

        }
        object_ptr = (void *) (((u8 *) object_ptr) + 0x14);
        if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c) == object_ptr)
          break;
        value = node_ptr->s8_3;
      }

    }
  }
  if (frame.slot_58 < 0)
    goto label_1;
  GT_STORE_P(frame.slot_b8[0] , (void *) (node_ptr + 1));
  delta = node_ptr->u32_0;
  if (((s32) delta) < 0x10000)
  {
    if (delta < 0x10)
    {
      call_ptr = (void *) FUN_003b8044(delta);
    }
    else
    {
      call_ptr = 0;
    }
  }
  else
  {
    object_ptr = (LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((__INTPTR_TYPE__) (delta - 0x10000));
    if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
    {
      call_ptr = 0;
    }
    else
    {
      call_ptr = 0;
      if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < (((s32) ((u32) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50))) >> 2) * 0xcccccccdu))))
      {
        record_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x14));
        if (record_ptr == 0)
        {
          call_ptr = 0;
        }
        else
        {
          call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
        }
      }
    }
  }
  if (object2->s32_0 == 0)
  {
    item_ptr = (void *) FUN_00315030(call_ptr);
    if (item_ptr == 0)
    {
      frame.slot_58 = -1;
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_003ca37c_2, GT_LOAD_P(Vtable_003ca37c_ptr3, item_ptr->ptr_0)->ptr_8)(frame.slot_94, item_ptr);
    FUN_00314b18(object2, frame.slot_94);
    FUN_00314a98(frame.slot_94);
  }
  if (0xffff < ((s32) delta))
  {
    object_ptr = (LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((__INTPTR_TYPE__) (delta - 0x10000));
    if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
      goto label_2;
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < (((s32) ((u32) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50))) >> 2) * 0xcccccccdu))))
    {
      object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x14));
      if (object_ptr != 0)
      {
        record_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
        if (((void *) record_ptr) != GT_LOAD_P(void, object_ptr->voidptr_8))
        {
          owner_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
          while (1)
          {
            if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
            {
              delta = record_ptr->u32_c;
              if (delta == 0)
              {
                node_ptr = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 1;
                delta = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
                GT_STORE_P(frame.slot_b8[0] , (void *) node_ptr);
                if (object2->s32_0 != 0)
                {
                  FUN_00315390(object2, record_ptr->u32_0, delta);
                }
              }
              if (((s32) delta) < 1)
              {
                temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
              }
              else
              {
                offset = 0;
                call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
                while (1)
                {
                  FUN_00315590(frame.slot_88, object2, call_ptr, offset);
                  offset = offset + 1;
                  FUN_003c25f4(&frame.slot_58, frame.slot_b8, frame.slot_88, record_ptr->u32_8);
                  FUN_00314a98(frame.slot_88);
                  if (delta == offset)
                    break;
                  call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
                }

                temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
              }
            }
            else
            {
              FUN_ca7c_00315590(frame.slot_88, object2, record_ptr->u32_0, 0);
              FUN_003c25f4(&frame.slot_58, frame.slot_b8, frame.slot_88, record_ptr->u32_4);
              FUN_00314a98(frame.slot_88);
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
            }
            if (((void *) (((u8 *) record_ptr) + 16)) == temp_ptr)
              break;
            owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp7, record_ptr->ptr_14);
            record_ptr = (void *) (((u8 *) record_ptr) + 16);
          }

          goto label_3;
        }
        goto label_4;
      }
    }
    goto label_5;
  }
  switch (delta)
  {
    case 0:
      label_3:
    break;


    case 1:
      node_ptr = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 1;
      delta = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) node_ptr);
      if (delta != 0)
    {
      if (((s32) delta) < 0x10000)
      {
        if (delta < 0x10)
        {
          call_ptr = (void *) FUN_003b8044(delta);
        }
        else
        {
          call_ptr = 0;
        }
      }
      else
      {
        object_ptr = (LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((__INTPTR_TYPE__) (delta - 0x10000));
        if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
        {
          call_ptr = 0;
        }
        else
        {
          call_ptr = 0;
          if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < (((s32) ((u32) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50))) >> 2) * 0xcccccccdu))))
          {
            record_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x14));
            if (record_ptr == 0)
            {
              call_ptr = 0;
            }
            else
            {
              call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
            }
          }
        }
      }
      item_ptr = (void *) FUN_00315030(call_ptr);
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) FUN_003c0eb4();
      distance = 0;
      if (((void *) owner_ptr) == object_ptr)
      {
        distance = object2->s32_4;
      }
      if ((item_ptr == 0) || (distance == 0))
      {
        GT_STORE_P(frame.slot_88[0] , 0);
        GT_STORE_P(frame.slot_88[1] , 0);
        frame.slot_80 = 0;
        FUN_2d55_003c25f4(&frame.slot_58, frame.slot_b8, frame.slot_88, delta);
        FUN_00314a98(frame.slot_88);
      }
      else
      {
        GT_LOAD_FN(Vcall_003ca37c_2, GT_LOAD_P(Vtable_003ca37c_ptr3, item_ptr->ptr_0)->ptr_8)(frame.slot_a0, item_ptr);
        FUN_00314c3c(frame.slot_a0, distance);
        FUN_00314a98(frame.slot_a0);
        GT_LOAD_FN(Vcall_003ca37c_3, GT_LOAD_P(Vtable_003ca37c_ptr3, item_ptr->ptr_0)->ptr_c)(frame.slot_88, item_ptr, distance);
        FUN_2d55_003c25f4(&frame.slot_58, frame.slot_b8, frame.slot_88, delta);
        FUN_00314a98(frame.slot_88);
      }
    }

    default:
      label_5:
    frame.slot_58 = -1;

      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]);
      goto label_1;

    case 2:
      label_2:
    goto label_5;


    case 3:
      delta = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 1));
      FUN_e0f9_003b9380(frame.slot_88, delta, 0, &frame.slot_ec);
      offset = 0;
      if (0 < ((s32) delta))
    {
      do
      {
        if ((-1) < (*((s32 *) (((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_88[0]) + (-4)))))))
        {
          FUN_003abf30(frame.slot_88);
        }
        aux_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_88[0])) + offset);
        offset = offset + 1;
        word = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
        GT_STORE_P(frame.slot_b8[0] , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])) + 1));
        *aux_ptr = (s8) word;
      }
      while (delta != offset);
    }
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) FUN_003c0d2c();
      if (((void *) owner_ptr) == object_ptr)
    {
      GT_LOAD_FN(Vcall_003ca37c_1, GT_LOAD_P(Vtable_003ca37c_obj1, ((LocalView_p2r9s_b15_00_003ca37c_obj1 *) GT_LOAD_P(void, object2->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object2->voidptr_0), object2->s32_4, frame.slot_88);
    }
    else
    {
      FUN_00470a68(&frame.slot_c8, GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_88[0]), &frame.slot_e8);
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) FUN_003c0ba4();
      if (((void *) owner_ptr) == object_ptr)
      {
        GT_LOAD_FN(Vcall_003ca37c_1, GT_LOAD_P(Vtable_003ca37c_obj1, ((LocalView_p2r9s_b15_00_003ca37c_obj1 *) GT_LOAD_P(void, object2->voidptr_0))->ptr_0)->ptr_20)((void *) GT_LOAD_P(void, object2->voidptr_0), object2->s32_4, &frame.slot_c8);
      }
      if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_c8), gen_arru8_00573498))
      {
        thunk_FUN_00360654(((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_c8) + (-0xc))), &frame.slot_ed);
      }
    }
      record_ptr = (void *) (((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_88[0]) + (-0xc))));
      if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_88[0]), gen_arru32_00571298))
    {
      thunk_FUN_00331254(record_ptr, &frame.slot_ee);
    }
      break;

    case 4:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_e9 = (s8) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))) + 1))));
      object_ptr = (void *) FUN_003c0a2c();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_e9);
      label_6:
      GT_LOAD_FN(Vcall_003ca37c_4, GT_LOAD_P(Vtable_003ca37c_ptr3, item_ptr->ptr_0)->ptr_20)(item_ptr, object_ptr, node_ptr);

    }
      break;

    case 5:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_ea = (s8) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))) + 1))));
      object_ptr = (void *) FUN_003c08b4();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_ea);
      goto label_6;
    }
      break;

    case 6:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_eb = (s8) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))) + 1))));
      object_ptr = (void *) FUN_003c073c();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_eb);
      goto label_6;
    }
      break;

    case 7:
      delta = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))) + 1))));
      FUN_00315e84(object2, (s32) ((s8) delta));
      break;

    case 8:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_dc[0] = (u16) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))) + 2))));
      object_ptr = (void *) FUN_003c05c4();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) frame.slot_dc;
      goto label_6;
    }
      break;

    case 9:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      delta = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      frame.slot_de = (u16) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))) + 2))));
      object_ptr = (void *) FUN_003c044c((s8) delta, GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c));
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_de);
      goto label_6;
    }
      break;

    case 10:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_cc = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 1));
      object_ptr = (void *) FUN_003c02d4();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_cc);
      goto label_6;
    }
      break;

    case 0xb:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_d0 = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 1));
      object_ptr = (void *) FUN_0039a8d4();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_d0);
      goto label_6;
    }
      break;

    case 0xc:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_d4 = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      GT_STORE_P(frame.slot_b8[0] , (void *) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 1));
      object_ptr = (void *) FUN_00399db0();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_d4);
      goto label_6;
    }
      break;

    case 0xd:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_a8 = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      frame.slot_a4 = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))[1];
      GT_STORE_P(frame.slot_b8[0] , (void *) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 2));
      object_ptr = (void *) FUN_003c015c();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_a8);
      goto label_6;
    }
      break;

    case 0xe:
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      frame.slot_b0 = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      frame.slot_ac = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]))[1];
      GT_STORE_P(frame.slot_b8[0] , (void *) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 2));
      object_ptr = (void *) FUN_003bffe4();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_b0);
      goto label_6;
    }
      break;

    case 0xf:
      delta = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0])->u32_0;
      node_ptr = GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 1;
      GT_STORE_P(frame.slot_b8[0] , (void *) (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]) + 2));
      frame.slot_d8 = gt_fpu_bits(FUN_0036dec8(delta, node_ptr->u32_0));
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) FUN_00399db0();
      if (((void *) owner_ptr) == object_ptr)
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      node_ptr = (void *) (&frame.slot_d8);
      goto label_6;
    }

  }

  label_4:
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr4, frame.slot_b8[0]);

  label_1:
  GT_STORE_P(frame.slot_b8[0] , (void *) node_ptr);

  FUN_003bb734(GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50), GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_4c), &frame.slot_ef);
  if (GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50) != 0)
  {
    FUN_00331254((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_ptr5, frame.slot_50)));
  }
  record_ptr = (void *) (((LocalView_p2r9s_b15_00_003ca37c_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_54) + (-0xc))));
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9s_b15_00_003ca37c_tmp2, frame.slot_54), gen_arru32_00571298))
  {
    thunk_FUN_00331254(record_ptr, &frame.slot_f0);
  }
  return node_ptr;
}
/* gt-local-literal: compiler-generated switch jump table */
