/* GT PSP EBOOT 0x00372ac0 - leaf helper */
#include "p2r9s_b13_01.h"
void *p2r9s_p2r9s_b13_01_00372ac0(Arg0Object_763871 *object, u32 value2)
{
  Frame_00372ac0 frame;
  u8 result;
  LocalView_p2r9s_b13_01_00372ac0_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  LocalView_p2r9s_b13_01_00372ac0_ptr *item_ptr;
  LocalView_p2r9s_b13_01_00372ac0_tmp5 *node_ptr;
  LocalView_p2r9s_b13_01_00372ac0_ptr2 *record_ptr;
  LocalView_p2r9s_b13_01_00372ac0_ptr *owner_ptr;
  LocalView_p2r9s_b13_01_00372ac0_tmp6 *target_ptr;
  LocalView_p2r9s_b13_01_00372ac0_tmp7 *slot_ptr;
  LocalView_p2r9s_b13_01_00372ac0_tmp8 *entry_ptr;
  u32 *data_ptr;
  void *cursor;
  LocalView_p2r9s_b13_01_00372ac0_ptr5 *context_ptr;
  LocalView_p2r9s_b13_01_00372ac0_ptr6 *link_ptr;
  void *scan_ptr;
  LocalView_p2r9s_b13_01_00372ac0_tmp11 *handle_ptr;
  void *walk_ptr;
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  frame.slot_50 = value2;
  if ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 1) != 0)
    goto label_1;
  frame.slot_54 = ((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0xb;
  if (frame.slot_54 == 0)
  {
    if ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 2) == 0)
    {
      node_ptr = (void *) FUN_0037234c(object, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c));
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
      frame.slot_54 = (u32) ((__UINTPTR_TYPE__) node_ptr);
    }
    else
    {
      context_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c);
      node_ptr = 0;
      handle_ptr = 0;
      if (context_ptr->s32_0 != 0)
      {
        do
        {
          frame.slot_54 = (u32) ((__UINTPTR_TYPE__) handle_ptr);
          entry_ptr = (void *) FUN_91c7_0037234c(object, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c));
          context_ptr = ((void *) context_ptr) + 4;
          node_ptr = ((void *) entry_ptr) + frame.slot_54;
          handle_ptr = (void *) node_ptr;
        }
        while (context_ptr->s32_0 != 0);
        call_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
        frame.slot_54 = (u32) ((__UINTPTR_TYPE__) node_ptr);
      }
    }
    GT_STORE_P(object->voidptr_10 , (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0x7ff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xb))));
    if (frame.slot_54 != (((u32) ((__UINTPTR_TYPE__) node_ptr)) & 0x1fffff))
    {
      GT_STORE_P(object->voidptr_10 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0x7ff)));
    }
    if (frame.slot_54 != 0)
      goto label_2;
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  }
  else
  {
    label_2:
    entry_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp8 *) ((__INTPTR_TYPE__) ((frame.slot_54 * 4) + 8));

    GT_STORE_P(frame.slot_78 , (void *) FUN_00331da0(entry_ptr));
    if (GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78))[1] = 0;
      GT_STORE_P(frame.slot_74 , (LocalView_p2r9s_b13_01_00372ac0_tmp7 *) FUN_73c9_00331da0(entry_ptr));
      if (GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74) != 0)
      {
        GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74)->u32_4 = 0;
      }
      if ((object->u32_10 & 2) == 0)
      {
        FUN_00372638(object, &frame.slot_78, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c));
      }
      else
      {
        context_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c);
        if (context_ptr->s32_0 != 0)
        {
          do
          {
            context_ptr = ((void *) context_ptr) + 4;
            FUN_6c6e_00372638(object, &frame.slot_78, gt_ptr_from_u32(((u32 *) context_ptr)[-1]));
          }
          while (context_ptr->s32_0 != 0);
        }
      }
      entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78);
      GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78));
      if ((GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78) != 0) && (((u32) ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78))[1]) != frame.slot_54))
      {
        label_3:
        FUN_00373b04();

      }
      if ((object->u32_10 & 4) == 0)
      {
        if ((object->u32_10 & 0x7f8) == 0)
        {
          GT_STORE_P(frame.slot_64 , (void *) ((GenCode ) gen_code_00372080));
        }
        else
        {
          GT_STORE_P(frame.slot_64 , (LocalView_p2r9s_b13_01_00372ac0_tmp *) ((__INTPTR_TYPE__) gen_func_003720a8));
        }
      }
      else
      {
        GT_STORE_P(frame.slot_64 , (LocalView_p2r9s_b13_01_00372ac0_tmp *) ((__INTPTR_TYPE__) gen_func_003733c0));
      }
      GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74));
      if (GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74) == 0)
      {
        FUN_00372274(object, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp, frame.slot_64), GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78));
      }
      else
      {
        GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78))[1]));
        slot_ptr = 0;
        call_ptr = 0;
        if (GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_60) != 0)
        {
          data_ptr = (void *) gen_arru32_0056ecf0;
          call_ptr = 0;
          owner_ptr = (LocalView_p2r9s_b13_01_00372ac0_ptr *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78)) + 8);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78);
          slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74);
          label_4:
          object_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) * 4));

          call_ptr = ((u8 *) call_ptr) + 1;
          GT_STORE_P(slot_ptr->ptr_8 , (void *) data_ptr);
          link_ptr = (void *) item_ptr;
          target_ptr = (void *) slot_ptr;
          if (GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_60) != call_ptr)
          {
            while (1)
            {
              slot_ptr = ((void *) target_ptr) + 4;
              item_ptr = ((void *) link_ptr) + 4;
              data_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) owner_ptr));
              if (data_ptr == gen_arru32_0056ecf0)
                break;
              do
              {
                object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp, frame.slot_64)))(object, link_ptr->u32_c, *data_ptr));
                if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
                  goto label_4;
                object_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp *) (((u8 *) entry_ptr) + ((((u8 *) data_ptr) - ((u8 *) owner_ptr)) & 0xfffffffcU));
                data_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
                object_ptr->u32_8 = 0;
              }
              while (data_ptr != gen_arru32_0056ecf0);
              object_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) << 2));
              call_ptr = ((u8 *) call_ptr) + 1;
              GT_STORE_P(target_ptr->ptr_c , (void *) gen_arru8_0056ecf0);
              link_ptr = (void *) item_ptr;
              target_ptr = (void *) slot_ptr;
              if (GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_60) == call_ptr)
                goto label_5;
            }

            goto label_4;
          }
          label_5:
          node_ptr = 0;

          slot_ptr = 0;
          call_ptr = 0;
          owner_ptr = (void *) (((u8 *) entry_ptr) + 8);
          item_ptr = (LocalView_p2r9s_b13_01_00372ac0_ptr *) (((u8 *) record_ptr) + 8);
          do
          {
            while (entry_ptr->s32_8 != 0)
            {
              node_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp5 *) (((u8 *) node_ptr) + 1);
              call_ptr = ((u8 *) call_ptr) + 1;
              item_ptr->u32_0 = record_ptr->u32_8;
              entry_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp8 *) (((u8 *) entry_ptr) + 4);
              item_ptr = (LocalView_p2r9s_b13_01_00372ac0_ptr *) (((u8 *) item_ptr) + 4);
              record_ptr = (LocalView_p2r9s_b13_01_00372ac0_ptr2 *) (((u8 *) record_ptr) + 4);
              if (((void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_60)) == node_ptr)
                goto label_6;
            }

            node_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp5 *) (((u8 *) node_ptr) + 1);
            slot_ptr = ((void *) slot_ptr) + 1;
            owner_ptr->u32_0 = record_ptr->u32_8;
            entry_ptr = ((void *) entry_ptr) + 4;
            owner_ptr = owner_ptr + 1;
            record_ptr = ((void *) record_ptr) + 4;
          }
          while (((void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_60)) != node_ptr);
        }
        label_6:
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_58))[1], (void *) call_ptr);

        GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp8, frame.slot_5c)->ptr_4 , (void *) slot_ptr);
        if (((u32) (((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78))[1] + GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74)->u32_4)) != frame.slot_54)
          goto label_3;
        FUN_00372274(object, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp, frame.slot_64), GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74));
        entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74);
        slot_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74)->voidptr_4);
        if (slot_ptr != 0)
        {
          GT_STORE_P(frame.slot_70 , gt_ptr_from_u32((u32) gt_u32_from_ptr(slot_ptr) * 4 + gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74)) + 4));
          GT_STORE_P(frame.slot_6c , 0);
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78);
          target_ptr = (void *) slot_ptr;
          call_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78))[1]);
          label_7:
          do
          {
            slot_ptr = ((void *) slot_ptr) + (-1);
            GT_STORE_P(frame.slot_68 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_70)->voidptr_0));
            if (call_ptr != 0)
            {
              item_ptr = (LocalView_p2r9s_b13_01_00372ac0_ptr *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) record_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr))) + 1);
              owner_ptr = (LocalView_p2r9s_b13_01_00372ac0_ptr *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) slot_ptr + (u32) (__UINTPTR_TYPE__) record_ptr + (u32) (__UINTPTR_TYPE__) call_ptr)) + 2);
              handle_ptr = 0;
              GT_STORE_P(frame.slot_40 , (void *) record_ptr);
              GT_STORE_P(frame.slot_3c , (void *) target_ptr);
              node_ptr = call_ptr;
              while (1)
              {
                walk_ptr = ((u8 *) node_ptr) - 1;
                object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 (*)(void *, u32, void *)) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp, frame.slot_64)))(object, item_ptr->u32_0, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp, frame.slot_68)));
                record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_40);
                target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp6, frame.slot_3c);
                if (((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))) < 1)
                  break;
                node_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
                handle_ptr = handle_ptr + 1;
                item_ptr = item_ptr + (-1);
                GT_STORE_P(owner_ptr->ptr_0 , (void *) ((void *) node_ptr));
                owner_ptr = owner_ptr + (-1);
                if (call_ptr == handle_ptr)
                {
                  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_40))[(((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) slot_ptr))) + 2], (void *) ((void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp, frame.slot_68)));
                  GT_STORE_P(frame.slot_6c , (void *) (GT_LOAD_P(void, frame.slot_6c) + 1));
                  GT_STORE_P(frame.slot_70 , (void *) (GT_LOAD_P(void, frame.slot_70) + (-1)));
                  call_ptr = walk_ptr;
                  if (GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp6, frame.slot_3c) != GT_LOAD_P(void, frame.slot_6c))
                    goto label_7;
                  goto label_8;
                }
                node_ptr = walk_ptr;
              }

              call_ptr = node_ptr;
            }
            GT_STORE_P(((GT_PTR32(void) *) record_ptr)[(((u32) ((__UINTPTR_TYPE__) call_ptr)) + ((u32) ((__UINTPTR_TYPE__) slot_ptr))) + 2], (void *) ((void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp, frame.slot_68)));
            GT_STORE_P(frame.slot_6c , (void *) (GT_LOAD_P(void, frame.slot_6c) + 1));
            GT_STORE_P(frame.slot_70 , (void *) (GT_LOAD_P(void, frame.slot_70) + (-1)));
          }
          while (target_ptr != GT_LOAD_P(void, frame.slot_6c));

          label_8:
          record_ptr->u32_4 = record_ptr->u32_4 + entry_ptr->s32_4;

        }
        FUN_00331254(GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp7, frame.slot_74));
      }
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78)->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c));
      GT_STORE_P(object->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, frame.slot_78));
      object->u32_10 = object->u32_10 | 1;
    }
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  }
  if (frame.slot_50 < ((u32) ((__UINTPTR_TYPE__) call_ptr)))
  {
    return 0;
  }
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  if ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 1) == 0)
  {
    if ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 2) == 0)
    {
      entry_ptr = (void *) FUN_003724ac(object, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c), frame.slot_50);
      return entry_ptr;
    }
    context_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c);
    entry_ptr = (void *) GT_LOAD_P(void, context_ptr->voidptr_0);
    if (entry_ptr == 0)
    {
      return 0;
    }
    do
    {
      entry_ptr = (void *) FUN_003724ac(object, entry_ptr, frame.slot_50);
      if (entry_ptr != 0)
      {
        return entry_ptr;
      }
      context_ptr = context_ptr + 1;
      entry_ptr = (void *) GT_LOAD_P(void, context_ptr->voidptr_0);
    }
    while (entry_ptr != 0);
    return 0;
  }
  label_1:
  if ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 4) == 0)
  {
    if ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0x7f8) == 0)
    {
      call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c)->voidptr_4);
      if (call_ptr == 0)
      {
        return 0;
      }
      handle_ptr = 0;
      node_ptr = call_ptr;
      do
      {
        walk_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 1));
        entry_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32((u32) gt_u32_from_ptr(walk_ptr) * 4 + gt_u32_from_ptr(GT_LOAD_P(u8, object->ptr_c)) + 8)));
        if (entry_ptr->u32_8 <= frame.slot_50)
        {
          if (frame.slot_50 < (entry_ptr->u32_8 + entry_ptr->s32_c))
          {
            return entry_ptr;
          }
          handle_ptr = walk_ptr + 1;
          walk_ptr = node_ptr;
        }
        call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) handle_ptr) + (u32) (__UINTPTR_TYPE__) walk_ptr));
        node_ptr = walk_ptr;
      }
      while (((void *) handle_ptr) < walk_ptr);
    }
    else
    {
      handle_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c);
      call_ptr = (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0x7ff) >> 3));
      aux_ptr = (void *) FUN_00371edc(call_ptr, object);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_tmp5, handle_ptr->ptr_4);
      if (node_ptr != 0)
      {
        scan_ptr = 0;
        walk_ptr = node_ptr;
        do
        {
          cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) node_ptr)) >> 1));
          entry_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32((u32) gt_u32_from_ptr(cursor) * 4 + gt_u32_from_ptr((void *) handle_ptr) + 8)));
          temp_ptr = (void *) FUN_00371da0(call_ptr, aux_ptr, ((void *) entry_ptr) + 8, &frame.slot_80);
          FUN_ec41_00371da0(((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xf, 0, temp_ptr, &frame.slot_7c);
          if (frame.slot_80 <= frame.slot_50)
          {
            scan_ptr = cursor + 1;
            cursor = walk_ptr;
            if (frame.slot_50 < (frame.slot_80 + frame.slot_7c))
            {
              return entry_ptr;
            }
          }
          node_ptr = (LocalView_p2r9s_b13_01_00372ac0_tmp5 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) cursor)));
          walk_ptr = cursor;
        }
        while (scan_ptr < cursor);
        return 0;
      }
    }
  }
  else
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00372ac0_ptr2, object->ptr_c);
    call_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
    if (call_ptr != 0)
    {
      walk_ptr = 0;
      handle_ptr = call_ptr;
      do
      {
        scan_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 1));
        entry_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32((u32) gt_u32_from_ptr(scan_ptr) * 4 + gt_u32_from_ptr((void *) node_ptr) + 8)));
        result = FUN_00371f68((void *) (((u8 *) (entry_ptr + 4)) - entry_ptr->s32_4));
        aux_ptr = (void *) FUN_d6f0_00371edc(result, object);
        aux_ptr = (void *) FUN_5aeb_00371da0(result, aux_ptr, ((void *) entry_ptr) + 8, &frame.slot_7c);
        FUN_ec41_00371da0(result & 0xf, 0, aux_ptr, &frame.slot_80);
        if (frame.slot_7c <= frame.slot_50)
        {
          walk_ptr = scan_ptr + 1;
          scan_ptr = handle_ptr;
          if (frame.slot_50 < (frame.slot_7c + frame.slot_80))
          {
            return entry_ptr;
          }
        }
        call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) walk_ptr) + (u32) (__UINTPTR_TYPE__) scan_ptr));
        handle_ptr = scan_ptr;
      }
      while (walk_ptr < scan_ptr);
    }
  }

  return 0;
}
