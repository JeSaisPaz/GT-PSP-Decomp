/* GT PSP EBOOT 0x003b2d50 - leaf helper */
#include "p2r9g_b14_01.h"
#include "../include/gt_div.h"
void p2r9g_p2r9g_b14_01_003b2d50(Arg0Object_446357 *value, s32 *object2)
{
  Frame_003b2d50 frame;
  LocalView_p2r9g_b14_01_003b2d50_tmp *object_ptr;
  LocalView_p2r9g_b14_01_003b2d50_tmp2 *item_ptr;
  void *aux_ptr;
  void *cursor;
  LocalView_p2r9g_b14_01_003b2d50_ptr *node_ptr;
  LocalView_p2r9g_b14_01_003b2d50_ptr2 *record_ptr;
  LocalView_p2r9g_b14_01_003b2d50_ptr3 *owner_ptr;
  void *scan_ptr;
  LocalView_p2r9g_b14_01_003b2d50_tmp6 *target_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b14_01_003b2d50_ptr4 *slot_ptr;
  LocalView_p2r9g_b14_01_003b2d50_ptr5 *entry_ptr;
  LocalView_p2r9g_b14_01_003b2d50_ptr6 *context_ptr;
  LocalView_p2r9g_b14_01_003b2d50_ptr7 *link_ptr;
  LocalView_p2r9g_b14_01_003b2d50_ptr8 *handle_ptr;
  s32 *call_ptr;
  float value_f;
  float scale_f;
  call_ptr = ((void *) value) + 4;
  GT_STORE_P(frame.slot_ac , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, value->ptr_c));
  GT_STORE_P(frame.slot_5c , (void *) object2);
  object_ptr = (void *) FUN_0035b444(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac), call_ptr);
  context_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_10);
  if ((context_ptr == 0) || ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, context_ptr->ptr_10), GT_STORE_P(context_ptr->ptr_10 , (void *) (((void *) item_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) item_ptr) + (-1))) != 0)))
    goto label_1;
  link_ptr = (void *) GT_LOAD_P(void, context_ptr->voidptr_c);
  item_ptr = (void *) FUN_003adf48();
  frame.slot_a8 = 4;
  target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, item_ptr->ptr_34);
  if (target_ptr == 0)
  {
    temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
    label_2:
    node_ptr = (void *) FUN_6769_003add0c(temp_ptr, item_ptr->u32_28, &frame.slot_a8, gen_code_003adb40);

    target_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    GT_STORE_P(item_ptr->ptr_34 , (void *) target_ptr);
  }
  else
    if (target_ptr->s32_10 != 4)
  {
    temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
    goto label_2;
  }
  if (link_ptr != 0)
  {
    target_ptr->s32_1c = target_ptr->s32_1c + (-1);
    GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, target_ptr->ptr_c));
    GT_STORE_P(target_ptr->ptr_c , (void *) link_ptr);
  }
  context_ptr->s32_c = 0;
  FUN_003adff0(context_ptr);
  item_ptr = (void *) FUN_003adf48();
  frame.slot_a8 = 0x14;
  target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, item_ptr->ptr_34);
  if (target_ptr == 0)
  {
    temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
    label_3:
    node_ptr = (void *) FUN_6769_003add0c(temp_ptr, item_ptr->u32_28, &frame.slot_a8, gen_code_003adb40);

    target_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    GT_STORE_P(item_ptr->ptr_34 , (void *) target_ptr);
  }
  else
    if (target_ptr->s32_10 != 0x14)
  {
    temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
    goto label_3;
  }
  if (context_ptr != 0)
  {
    target_ptr->s32_1c = target_ptr->s32_1c + (-1);
    GT_STORE_P(context_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, target_ptr->ptr_c));
    GT_STORE_P(target_ptr->ptr_c , (void *) context_ptr);
  }
  label_1:
  FUN_003b2bfc(object_ptr);

  GT_STORE_P(frame.slot_94 , 0);
  temp_ptr = 0;
  value->s32_14 = value->s32_14 + (-1);
  GT_STORE_P(frame.slot_90 , 0);
  frame.slot_8c = 0;
  object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_5c)->ptr_0)->voidptr_0);
  if (object_ptr != 0)
  {
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_c);
  }
  GT_STORE_P(frame.slot_64 , (void *) (((void *) value) + 0x34));
  FUN_000b459c(((s32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_5c)->ptr_0))[3], temp_ptr, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, value->ptr_28)->voidptr_c), GT_LOAD_P(void, frame.slot_64), &frame.slot_94);
  GT_STORE_P(frame.slot_60 , (void *) (&value->ptr_28));
  GT_STORE_P(frame.slot_58 , (void *) (&value->voidptr_18));
  GT_STORE_P(frame.slot_80 , (void *) GT_LOAD_P(s32, frame.slot_90));
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr, frame.slot_94);
  if (((void *) GT_LOAD_P(s32, frame.slot_90)) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr, frame.slot_94))
  {
    do
    {
      scale_f = GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_5c)->ptr_0)->f32_4;
      value_f = (float) FUN_000b2e08(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_5c)->ptr_0)->voidptr_c), GT_LOAD_P(void, node_ptr->voidptr_0), GT_LOAD_P(void, frame.slot_64));
      scale_f = GenAddF(scale_f, value_f);
      link_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      record_ptr = (void *) call_ptr;
      if (((void *) call_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, value->ptr_c))
      {
        context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, value->ptr_c);
        do
        {
          object_ptr = (void *) FUN_000b1d6c(*((u32 *) (((LocalView_p2r9g_b14_01_003b2d50_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, context_ptr->ptr_10) + 0xc)))), link_ptr);
          if (object_ptr != 0)
          {
            link_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            record_ptr = (void *) context_ptr;
            goto label_4;
          }
          context_ptr = (void *) thunk_FUN_0035b100(context_ptr);
        }
        while (((void *) call_ptr) != context_ptr);
        link_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        record_ptr = (void *) context_ptr;
      }
      label_4:
      if (((void *) record_ptr) == call_ptr)
      {
        temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_18);
        label_5:
        context_ptr = (void *) FUN_003add9c(temp_ptr, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, value->ptr_1c), link_ptr, context_ptr);

        GT_STORE_P(frame.slot_68 , (void *) (((u8 *) value) + 0x1c));
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, value->ptr_1c) == context_ptr)
        {
          frame.slot_7c = node_ptr->s32_0;
        }
        else
        {
          if ((*((float *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0)) + 4))) <= scale_f)
          {
            link_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            goto label_6;
          }
          frame.slot_7c = node_ptr->s32_0;
        }
        object_ptr = (void *) FUN_003adf48();
        frame.slot_a8 = 0x14;
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_30);
        if (item_ptr == 0)
        {
          temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
          label_7:
          owner_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_a8, gen_code_003adb40);

          GT_STORE_P(frame.slot_70 , (void *) (((u8 *) object_ptr) + 0x24));
          if (((void *) owner_ptr) != GT_LOAD_P(void, object_ptr->voidptr_28))
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, owner_ptr->ptr_0);
            if (item_ptr->s32_10 != frame.slot_a8)
            {
              link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_c);
              goto label_8;
            }
            GT_STORE_P(object_ptr->ptr_30 , (void *) item_ptr);
            label_9:
            slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c);

            if (slot_ptr == 0)
            {
              scan_ptr = (void *) ((__INTPTR_TYPE__) (((item_ptr->s32_10 - 1U) & 0xfffffffc) + 4));
              object_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, item_ptr->ptr_14)))));
              GT_STORE_P(frame.slot_98 , (void *) FUN_003b2964(object_ptr));
              if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98) != 0)
              {
                link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_4);
                if (link_ptr == GT_LOAD_P(void, item_ptr->voidptr_8))
                {
                  fn_str_vector_m_insert_aux_003afb64(item_ptr, link_ptr, &frame.slot_98);
                }
                else
                {
                  if (link_ptr == 0)
                  {
                    target_ptr = 0;
                  }
                  else
                  {
                    GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98));
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_4);
                  }
                  GT_STORE_P(item_ptr->ptr_4 , (void *) (((u8 *) target_ptr) + 4));
                }
                cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, item_ptr->ptr_14);
                GT_STORE_P(item_ptr->ptr_18 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, item_ptr->voidptr_18)) + (u32) (__UINTPTR_TYPE__) cursor))));
                GT_STORE_P(item_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98));
                GT_STORE_P(item_ptr->ptr_14 , gt_ptr_from_u32(gt_u32_from_ptr(cursor) + (gt_u32_from_ptr(cursor) >> 1)));
                link_ptr = (LocalView_p2r9g_b14_01_003b2d50_ptr7 *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * gt_udiv((u32) ((__INTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (((u8 *) object_ptr) - ((u8 *) scan_ptr))))), (u32) ((__INTPTR_TYPE__) scan_ptr))));
                GT_STORE_P(link_ptr->ptr_0 , 0);
                handle_ptr = (LocalView_p2r9g_b14_01_003b2d50_ptr8 *) ((__INTPTR_TYPE__) (((u8 *) link_ptr) - ((u8 *) scan_ptr)));
                if (((void *) link_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))
                {
                  if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)) == handle_ptr)
                  {
                    GT_STORE_P(handle_ptr->ptr_0 , (void *) link_ptr);
                  }
                  else
                  {
                    while (1)
                    {
                      entry_ptr = (void *) handle_ptr;
                      GT_STORE_P(entry_ptr->ptr_0 , (void *) link_ptr);
                      handle_ptr = (LocalView_p2r9g_b14_01_003b2d50_ptr8 *) ((__INTPTR_TYPE__) (((u8 *) entry_ptr) - ((u8 *) scan_ptr)));
                      if (((void *) handle_ptr) == GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))
                        break;
                      link_ptr = (void *) entry_ptr;
                    }

                    GT_STORE_P(handle_ptr->ptr_0 , (void *) entry_ptr);
                  }
                }
              }
              goto label_10;
            }
            object_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
            goto label_11;
          }
          link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_c);
          label_8:
          if (link_ptr == 0)
          {
            frame.slot_74 = ((object_ptr->s32_10 - 1U) & 0xfffffffc) + 4;
            frame.slot_78 = frame.slot_74 * ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_14)));
            item_ptr = (void *) FUN_003ad544();
            handle_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, item_ptr->ptr_14);
            entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr5, handle_ptr->ptr_0);
            cursor = (void *) GT_LOAD_P(void, entry_ptr->voidptr_4);
            scan_ptr = (void *) ((__INTPTR_TYPE__) (((frame.slot_78 + 7U) >> 3) + 1));
            link_ptr = (void *) entry_ptr;
            if (cursor < scan_ptr)
            {
              label_12:
              if (((void *) handle_ptr) == link_ptr)
              {
                cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_18);
                if (GT_LOAD_P(void, item_ptr->voidptr_18) <= scan_ptr)
                {
                  cursor = scan_ptr;
                }
                frame.slot_50 = (u32) ((__UINTPTR_TYPE__) scan_ptr);
                GT_STORE_P(frame.slot_98 , (void *) FUN_003274d8(0x10, ((u32) ((__UINTPTR_TYPE__) cursor)) << 3));
                if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98) != 0)
                {
                  link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_4);
                  GT_STORE_P(item_ptr->ptr_18 , (void *) (GT_LOAD_P(void, item_ptr->voidptr_18) + (item_ptr->u32_18 >> 1)));
                  if (link_ptr == GT_LOAD_P(void, item_ptr->voidptr_8))
                  {
                    fn_str_vector_m_insert_aux_b23f_003ad3d4(item_ptr, link_ptr, &frame.slot_98);
                  }
                  else
                  {
                    target_ptr = 0;
                    if (link_ptr != 0)
                    {
                      GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98));
                      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_4);
                    }
                    GT_STORE_P(item_ptr->ptr_4 , (void *) ((LocalView_p2r9g_b14_01_003b2d50_tmp6 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) target_ptr)) + 4))));
                  }
                  GT_STORE_P(item_ptr->ptr_1c , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c))))));
                  ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((void *) cursor));
                  target_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, item_ptr->ptr_20))) + cursor;
                  GT_STORE_P(item_ptr->ptr_20 , (void *) target_ptr);
                  if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
                  {
                    link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, item_ptr->ptr_14);
                    do
                    {
                      handle_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
                      if ((((void *) link_ptr) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)) < ((void *) handle_ptr)))
                      {
                        aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1]);
                        goto label_13;
                      }
                      if (((void *) handle_ptr) <= ((void *) link_ptr))
                      {
                        if (((void *) link_ptr) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)))
                        {
                          aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1]);
                          goto label_13;
                        }
                        if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)) < ((void *) handle_ptr))
                          goto label_14;
                      }
                      link_ptr = (void *) handle_ptr;
                    }
                    while (1);
                  }
                  goto label_15;
                }
                goto label_16;
              }

              entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
              goto label_17;
            }
            link_ptr = (void *) handle_ptr;
            label_18:
            if (scan_ptr == cursor)
            {
              GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, entry_ptr->ptr_0));
            }
            else
            {
              GT_STORE_P(entry_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) scan_ptr))));
              entry_ptr = (LocalView_p2r9g_b14_01_003b2d50_ptr5 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) entry_ptr)) + (((((u8 *) cursor) - ((u8 *) scan_ptr)) * 2) * 4)));
              GT_STORE_P(entry_ptr->ptr_4 , (void *) scan_ptr);
            }

            GT_STORE_P(item_ptr->ptr_14 , (void *) link_ptr);
            scan_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, item_ptr->ptr_20))) + scan_ptr;
            GT_STORE_P(item_ptr->ptr_20 , (void *) scan_ptr);
            if (GT_LOAD_P(void, item_ptr->voidptr_24) < scan_ptr)
            {
              GT_STORE_P(item_ptr->ptr_24 , (void *) scan_ptr);
            }
            GT_STORE_P(frame.slot_a0 , (void *) ((LocalView_p2r9g_b14_01_003b2d50_ptr5 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) entry_ptr)) + 8))));
            label_19:
            if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0) != 0)
            {
              link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_4);
              if (link_ptr == GT_LOAD_P(void, object_ptr->voidptr_8))
              {
                fn_str_vector_m_insert_aux_003afb64(object_ptr, link_ptr, &frame.slot_a0);
              }
              else
              {
                if (link_ptr == 0)
                {
                  item_ptr = 0;
                }
                else
                {
                  GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0));
                  item_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp2 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_4);
                }
                GT_STORE_P(object_ptr->ptr_4 , (void *) ((LocalView_p2r9g_b14_01_003b2d50_tmp2 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + 4))));
              }
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_14);
              GT_STORE_P(object_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0));
              GT_STORE_P(object_ptr->ptr_18 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_18))) + ((u32) ((__UINTPTR_TYPE__) scan_ptr)))));
              GT_STORE_P(object_ptr->ptr_14 , gt_ptr_from_u32(gt_u32_from_ptr((u8 *) scan_ptr) + (gt_u32_from_ptr(scan_ptr) >> 1)));
              link_ptr = (LocalView_p2r9g_b14_01_003b2d50_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0))) + (frame.slot_74 * gt_udiv(frame.slot_78 - frame.slot_74, frame.slot_74))));
              GT_STORE_P(link_ptr->ptr_0 , 0);
              if (((void *) link_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0))
              {
                GT_STORE_P(*((GT_PTR32(void) *) (__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) link_ptr)) - frame.slot_74)), (void *) link_ptr);
                for (link_ptr = (LocalView_p2r9g_b14_01_003b2d50_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) link_ptr)) - frame.slot_74)); ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0)) != link_ptr; link_ptr = (LocalView_p2r9g_b14_01_003b2d50_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) link_ptr)) - frame.slot_74)))
                {
                  GT_STORE_P(*((GT_PTR32(void) *) (__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) link_ptr)) - frame.slot_74)), (void *) link_ptr);
                }

              }
            }

            link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_c);
            if (link_ptr != 0)
            {
              temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
              goto label_20;
            }
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_1c);
          }
          else
          {
            temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
            label_20:
            GT_STORE_P(object_ptr->ptr_c , (void *) temp_ptr);

            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_1c);
          }

          scan_ptr = (void *) (((u8 *) item_ptr) + 1);
          GT_STORE_P(object_ptr->ptr_1c , (void *) scan_ptr);
          if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, object_ptr->ptr_20)) < scan_ptr)
          {
            GT_STORE_P(object_ptr->ptr_20 , (void *) scan_ptr);
          }
          slot_ptr = 0;
          GT_STORE_P(frame.slot_a4 , (void *) link_ptr);
          if (link_ptr != 0)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_38);
            link_ptr->u32_20 = 0;
            GT_STORE_P(link_ptr->ptr_14 , (void *) temp_ptr);
            GT_STORE_P(link_ptr->ptr_10 , (LocalView_p2r9g_b14_01_003b2d50_tmp2 *) ((__INTPTR_TYPE__) frame.slot_a8));
            GT_STORE_P(link_ptr->ptr_0 , 0);
            GT_STORE_P(link_ptr->ptr_4 , 0);
            link_ptr->u32_8 = 0;
            link_ptr->u32_c = 0;
            link_ptr->u32_18 = 0;
            link_ptr->u32_1c = 0;
            owner_ptr = (void *) FUN_003afae4(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_70), owner_ptr, &frame.slot_a4);
            object_ptr->u32_34 = *((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_70)->ptr_0));
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, owner_ptr->ptr_0);
            GT_STORE_P(object_ptr->ptr_30 , (void *) item_ptr);
            goto label_9;
          }
        }
        else
        {
          if (item_ptr->s32_10 != 0x14)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            goto label_7;
          }
          slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c);
          if (slot_ptr == 0)
          {
            frame.slot_6c = ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, item_ptr->ptr_14))) * 0x14;
            object_ptr = (void *) FUN_003ad544();
            link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_14);
            entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
            cursor = (void *) ((__INTPTR_TYPE__) (((frame.slot_6c + 7U) >> 3) + 1));
            scan_ptr = (void *) GT_LOAD_P(void, entry_ptr->voidptr_4);
            handle_ptr = (void *) link_ptr;
            if (scan_ptr < cursor)
            {
              label_21:
              link_ptr = (void *) entry_ptr;

              if (((void *) entry_ptr) == handle_ptr)
              {
                scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_18);
                if (GT_LOAD_P(void, object_ptr->voidptr_18) <= cursor)
                {
                  scan_ptr = cursor;
                }
                GT_STORE_P(frame.slot_a4 , (void *) FUN_003274d8(0x10, ((u32) ((__UINTPTR_TYPE__) scan_ptr)) << 3));
                if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4) != 0)
                {
                  link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_4);
                  GT_STORE_P(object_ptr->ptr_18 , (void *) (GT_LOAD_P(void, object_ptr->voidptr_18) + (object_ptr->u32_18 >> 1)));
                  if (link_ptr == GT_LOAD_P(void, object_ptr->voidptr_8))
                  {
                    fn_str_vector_m_insert_aux_b23f_003ad3d4(object_ptr, link_ptr, &frame.slot_a4);
                  }
                  else
                  {
                    target_ptr = 0;
                    if (link_ptr != 0)
                    {
                      GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4));
                      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_4);
                    }
                    GT_STORE_P(object_ptr->ptr_4 , (void *) (((u8 *) target_ptr) + (4)));
                  }
                  GT_STORE_P(object_ptr->ptr_1c , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) scan_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_1c))))));
                  ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((void *) scan_ptr));
                  target_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp6 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) scan_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, object_ptr->ptr_20)))));
                  GT_STORE_P(object_ptr->ptr_20 , (void *) target_ptr);
                  if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
                  {
                    link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_14);
                    do
                    {
                      handle_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
                      if ((((void *) link_ptr) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)) < ((void *) handle_ptr)))
                      {
                        aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1]);
                        goto label_22;
                      }
                      if (((void *) handle_ptr) <= ((void *) link_ptr))
                      {
                        if (((void *) link_ptr) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)))
                        {
                          aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1]);
                          goto label_22;
                        }
                        if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)) < ((void *) handle_ptr))
                          goto label_23;
                      }
                      link_ptr = (void *) handle_ptr;
                    }
                    while (1);
                  }
                  goto label_24;
                }
                goto label_25;
              }
              goto label_26;
            }
            label_27:
            if (scan_ptr == cursor)
            {
              GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, entry_ptr->ptr_0));
            }
            else
            {
              GT_STORE_P(entry_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) (((u8 *) scan_ptr) - ((u8 *) cursor))));
              entry_ptr = (void *) (((u8 *) entry_ptr) + ((((u8 *) scan_ptr) - ((u8 *) cursor)) * 8));
              GT_STORE_P(entry_ptr->ptr_4 , (void *) cursor);
            }

            GT_STORE_P(object_ptr->ptr_14 , (void *) link_ptr);
            cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, object_ptr->ptr_20)))));
            GT_STORE_P(object_ptr->ptr_20 , (void *) cursor);
            if (GT_LOAD_P(void, object_ptr->voidptr_24) < cursor)
            {
              GT_STORE_P(object_ptr->ptr_24 , (void *) cursor);
            }
            GT_STORE_P(frame.slot_a0 , (void *) (((u8 *) entry_ptr) + (8)));
            label_28:
            if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0) != 0)
            {
              link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_4);
              if (link_ptr == GT_LOAD_P(void, item_ptr->voidptr_8))
              {
                fn_str_vector_m_insert_aux_003afb64(item_ptr, link_ptr, &frame.slot_a0);
              }
              else
              {
                if (link_ptr == 0)
                {
                  object_ptr = 0;
                }
                else
                {
                  GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0));
                  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_4);
                }
                GT_STORE_P(item_ptr->ptr_4 , (void *) (((u8 *) object_ptr) + (4)));
              }
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, item_ptr->ptr_14);
              GT_STORE_P(item_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0));
              GT_STORE_P(item_ptr->ptr_18 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_18))) + ((u32) ((__UINTPTR_TYPE__) scan_ptr)))));
              GT_STORE_P(item_ptr->ptr_14 , gt_ptr_from_u32(gt_u32_from_ptr((u8 *) scan_ptr) + (gt_u32_from_ptr(scan_ptr) >> 1)));
              link_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0)) + (((frame.slot_6c - 0x14U) / 0x14U) * 0x14));
              GT_STORE_P(link_ptr->ptr_0 , 0);
              handle_ptr = (void *) (((u8 *) link_ptr) + (-20));
              if (((void *) link_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0))
              {
                entry_ptr = (void *) handle_ptr;
                if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0) != handle_ptr)
                {
                  while (1)
                  {
                    GT_STORE_P(entry_ptr->ptr_0 , (void *) link_ptr);
                    link_ptr = (void *) entry_ptr;
                    handle_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0);
                    if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, frame.slot_a0)) == ((void *) (((u8 *) entry_ptr) + (-20))))
                      break;
                    entry_ptr = (void *) (((u8 *) entry_ptr) + (-20));
                  }

                }
                GT_STORE_P(handle_ptr->ptr_0 , (void *) link_ptr);
              }
            }

            label_10:
            slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c);

            if (slot_ptr != 0)
            {
              object_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
              goto label_11;
            }
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c);
          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
            label_11:
            GT_STORE_P(item_ptr->ptr_c , (void *) object_ptr);

            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c);
          }
          scan_ptr = (void *) (((u8 *) object_ptr) + 1);
          GT_STORE_P(item_ptr->ptr_1c , (void *) scan_ptr);
          if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, item_ptr->ptr_20)) < scan_ptr)
          {
            GT_STORE_P(item_ptr->ptr_20 , (void *) scan_ptr);
          }
        }
        slot_ptr->s32_10 = 0;
        slot_ptr->s32_c = frame.slot_7c;
        slot_ptr->s32_0 = 0;
        slot_ptr->s32_4 = 0;
        slot_ptr->s32_8 = 0;
        slot_ptr->s32_10 = slot_ptr->s32_10 + 1;
        node_ptr->s32_0 = 0;
        object_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_5c)->ptr_0);
        if (object_ptr != 0)
        {
          object_ptr->s32_10 = object_ptr->s32_10 + 1;
        }
        link_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
        GT_STORE_P(slot_ptr->ptr_0 , (void *) ((void *) object_ptr));
        GT_STORE_P(frame.slot_ac , (void *) slot_ptr);
        if ((link_ptr != 0) && ((object_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, link_ptr->ptr_10), GT_STORE_P(link_ptr->ptr_10 , (void *) (((u8 *) object_ptr) + (-1))), ((__UINTPTR_TYPE__) (((u8 *) object_ptr) + (-1))) == 0)))
        {
          handle_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_c);
          object_ptr = (void *) FUN_003adf48();
          GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
          item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
          if (item_ptr == 0)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            label_29:
            owner_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, owner_ptr->ptr_0);
            GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
          }
          else
            if (item_ptr->s32_10 != 4)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            goto label_29;
          }
          if (handle_ptr != 0)
          {
            GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
            GT_STORE_P(handle_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
            GT_STORE_P(item_ptr->ptr_c , (void *) handle_ptr);
          }
          link_ptr->u32_c = 0;
          FUN_003adff0(link_ptr);
          object_ptr = (void *) FUN_003adf48();
          GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
          item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
          if (item_ptr == 0)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            label_30:
            owner_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, owner_ptr->ptr_0);
            GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
          }
          else
            if (item_ptr->s32_10 != 0x14)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            goto label_30;
          }
          if (link_ptr != 0)
          {
            GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
            GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
            GT_STORE_P(item_ptr->ptr_c , (void *) link_ptr);
          }
        }
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac);
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac))[1] = gt_fpu_bits(scale_f);
        value_f = (float) FUN_000b2b48((void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac))[3]), *((u32 *) ((__INTPTR_TYPE__) ((*GT_LOAD_P(s32, frame.slot_60)) + 0xc))), GT_LOAD_P(void, frame.slot_64));
        owner_ptr->s32_8 = (s32) gt_fpu_bits(GenAddF(scale_f, value_f));
        if (((void *) ((s32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_68)->ptr_0))) != context_ptr)
        {
          object_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp *) ((__INTPTR_TYPE__) ((s32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_68)->ptr_0))[-1]);
          if (object_ptr == 0)
          {
            link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
          }
          else
          {
            object_ptr->s32_10 = object_ptr->s32_10 + 1;
            link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
          }
          GT_STORE_P(context_ptr->ptr_0 , (void *) object_ptr);
          if ((link_ptr != 0) && ((object_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, link_ptr->ptr_10), GT_STORE_P(link_ptr->ptr_10 , (void *) (((u8 *) object_ptr) + (-1))), ((__UINTPTR_TYPE__) (((u8 *) object_ptr) + (-1))) == 0)))
          {
            handle_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_c);
            object_ptr = (void *) FUN_003adf48();
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
            item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
            if (item_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              label_31:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
            }
            else
              if (item_ptr->s32_10 != 4)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              goto label_31;
            }
            if (handle_ptr != 0)
            {
              GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
              GT_STORE_P(handle_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
              GT_STORE_P(item_ptr->ptr_c , (void *) handle_ptr);
            }
            link_ptr->u32_c = 0;
            FUN_003adff0(link_ptr);
            object_ptr = (void *) FUN_003adf48();
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
            item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
            if (item_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              label_32:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
            }
            else
              if (item_ptr->s32_10 != 0x14)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              goto label_32;
            }
            if (link_ptr != 0)
            {
              GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
              GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
              GT_STORE_P(item_ptr->ptr_c , (void *) link_ptr);
            }
          }
          object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58)) + 4)));
          GT_STORE_P(*((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58)) + 4)), (void *) (((u8 *) object_ptr) + ((-4))));
          link_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) object_ptr) + (-4))));
          if ((link_ptr != 0) && ((object_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, link_ptr->ptr_10), GT_STORE_P(link_ptr->ptr_10 , (void *) (((u8 *) object_ptr) + (-1))), ((__UINTPTR_TYPE__) (((u8 *) object_ptr) + (-1))) == 0)))
          {
            handle_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_c);
            object_ptr = (void *) FUN_003adf48();
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
            item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
            if (item_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              label_33:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
            }
            else
              if (item_ptr->s32_10 != 4)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              goto label_33;
            }
            if (handle_ptr != 0)
            {
              GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
              GT_STORE_P(handle_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
              GT_STORE_P(item_ptr->ptr_c , (void *) handle_ptr);
            }
            link_ptr->u32_c = 0;
            FUN_003adff0(link_ptr);
            object_ptr = (void *) FUN_003adf48();
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
            item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
            if (item_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              label_34:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
            }
            else
              if (item_ptr->s32_10 != 0x14)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              goto label_34;
            }
            if (link_ptr != 0)
            {
              GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
              GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
              GT_STORE_P(item_ptr->ptr_c , (void *) link_ptr);
            }
          }
        }
        if (((void *) call_ptr) != record_ptr)
        {
          link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, record_ptr->ptr_10);
          if ((link_ptr != 0) && (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, link_ptr->ptr_10) == 0))
          {
            handle_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_c);
            object_ptr = (void *) FUN_cbb1_003adf48(record_ptr, call_ptr);
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
            item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
            if (item_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              label_35:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
            }
            else
              if (item_ptr->s32_10 != 4)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              goto label_35;
            }
            if (handle_ptr != 0)
            {
              GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
              GT_STORE_P(handle_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
              GT_STORE_P(item_ptr->ptr_c , (void *) handle_ptr);
            }
            link_ptr->u32_c = 0;
            FUN_003adff0(link_ptr);
            object_ptr = (void *) FUN_003adf48();
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
            item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
            if (item_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              label_36:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
            }
            else
              if (item_ptr->s32_10 != 0x14)
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
              goto label_36;
            }
            if (link_ptr != 0)
            {
              GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
              GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
              GT_STORE_P(item_ptr->ptr_c , (void *) link_ptr);
            }
          }
          GT_STORE_P(frame.slot_9c , (void *) record_ptr);
          object_ptr = (void *) FUN_0035b444(record_ptr, call_ptr);
          link_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_10);
          if ((link_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, link_ptr->ptr_10), GT_STORE_P(link_ptr->ptr_10 , (void *) (((u8 *) item_ptr) + (-1))), ((__UINTPTR_TYPE__) (((u8 *) item_ptr) + (-1))) == 0)))
          {
            handle_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_c);
            item_ptr = (void *) FUN_003adf48();
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
            target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, item_ptr->ptr_34);
            if (target_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
              label_37:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, item_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(item_ptr->ptr_34 , (void *) target_ptr);
            }
            else
              if (target_ptr->s32_10 != 4)
            {
              temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
              goto label_37;
            }
            if (handle_ptr != 0)
            {
              target_ptr->s32_1c = target_ptr->s32_1c + (-1);
              GT_STORE_P(handle_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, target_ptr->ptr_c));
              GT_STORE_P(target_ptr->ptr_c , (void *) handle_ptr);
            }
            link_ptr->u32_c = 0;
            FUN_003adff0(link_ptr);
            item_ptr = (void *) FUN_003adf48();
            GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
            target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp6, item_ptr->ptr_34);
            if (target_ptr == 0)
            {
              temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
              label_38:
              context_ptr = (void *) FUN_6769_003add0c(temp_ptr, item_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, context_ptr->ptr_0);
              GT_STORE_P(item_ptr->ptr_34 , (void *) target_ptr);
            }
            else
              if (target_ptr->s32_10 != 0x14)
            {
              temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_24);
              goto label_38;
            }
            if (link_ptr != 0)
            {
              target_ptr->s32_1c = target_ptr->s32_1c + (-1);
              GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr6, target_ptr->ptr_c));
              GT_STORE_P(target_ptr->ptr_c , (void *) link_ptr);
            }
          }
          FUN_1eba_003b2bfc(object_ptr);
          value->s32_14 = value->s32_14 + (-1);
        }
        FUN_003b0368(value, &frame.slot_ac);
        context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac);
        if ((GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac) != 0) && ((object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac))[4]), ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac))[4] = (u32) (__UINTPTR_TYPE__) (((u8 *) object_ptr) + (-1)), ((__UINTPTR_TYPE__) (((u8 *) object_ptr) + (-1))) == 0)))
        {
          link_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, frame.slot_ac))[3]);
          object_ptr = (void *) FUN_003adf48();
          GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
          item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
          if (item_ptr == 0)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            label_39:
            record_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, record_ptr->ptr_0);
            GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
          }
          else
            if (item_ptr->s32_10 != 4)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            goto label_39;
          }
          if (link_ptr != 0)
          {
            GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
            GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
            GT_STORE_P(item_ptr->ptr_c , (void *) link_ptr);
          }
          context_ptr->s32_c = 0;
          FUN_003adff0(context_ptr);
          object_ptr = (void *) FUN_003adf48();
          GT_STORE_P(frame.slot_98 , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
          item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_34);
          if (item_ptr == 0)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            label_40:
            record_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, &frame.slot_98, gen_code_003adb40);

            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, record_ptr->ptr_0);
            GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) item_ptr));
          }
          else
            if (item_ptr->s32_10 != 0x14)
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
            goto label_40;
          }
          if (context_ptr != 0)
          {
            GT_STORE_P(item_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, item_ptr->ptr_1c)) + (-1)));
            GT_STORE_P(context_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, item_ptr->ptr_c));
            GT_STORE_P(item_ptr->ptr_c , (void *) context_ptr);
          }
        }
      }
      else
      {
        if (!(((*((float *) (((LocalView_p2r9g_b14_01_003b2d50_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, record_ptr->ptr_10) + 4)))))) <= (scale_f)))
        {
          temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_18);
          goto label_5;
        }
        label_6:
        context_ptr = (void *) FUN_003adf48();

        frame.slot_a8 = 4;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, context_ptr->ptr_34);
        if (object_ptr == 0)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, context_ptr->ptr_24);
          label_41:
          record_ptr = (void *) FUN_ea6b_003add0c(object_ptr, context_ptr->s32_28, &frame.slot_a8, gen_code_003adb40);

          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, record_ptr->ptr_0);
          GT_STORE_P(context_ptr->ptr_34 , (void *) object_ptr);
        }
        else
          if (object_ptr->s32_10 != 4)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, context_ptr->ptr_24);
          goto label_41;
        }
        if (link_ptr == 0)
        {
          node_ptr->s32_0 = 0;
        }
        else
        {
          GT_STORE_P(object_ptr->ptr_1c , (void *) (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp2, object_ptr->ptr_1c)) + (-1)));
          GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_c));
          GT_STORE_P(object_ptr->ptr_c , (void *) link_ptr);
          node_ptr->s32_0 = 0;
        }
      }

      node_ptr = node_ptr + 1;
    }
    while (((void *) GT_LOAD_P(s32, frame.slot_80)) != node_ptr);
  }
  context_ptr = (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58)) + 4))));
  if (((void *) context_ptr) == (GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58)) + 8)))))
  {
    fn_str_vector_m_insert_aux_dfbf_003b03c8(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58), context_ptr, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_5c));
  }
  else
  {
    object_ptr = 0;
    if (context_ptr != 0)
    {
      object_ptr = (LocalView_p2r9g_b14_01_003b2d50_tmp *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2d50_3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_5c)->ptr_0);
      GT_STORE_P(context_ptr->ptr_0 , (void *) object_ptr);
      if (object_ptr == 0)
      {
        object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58)) + 4)));
      }
      else
      {
        object_ptr->s32_10 = object_ptr->s32_10 + 1;
        object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58)) + 4)));
      }
    }
    GT_STORE_P(*((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_tmp, frame.slot_58)) + 4)), (void *) (((u8 *) object_ptr) + (4)));
  }
  FUN_003adb10(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr, frame.slot_94), GT_LOAD_P(s32, frame.slot_90), frame.slot_b0);
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr, frame.slot_94) != 0)
  {
    FUN_af41_003b2bfc((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr, frame.slot_94));
  }
  return;
  label_14:
  aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1]);

  label_13:
  GT_STORE_P(item_ptr->ptr_20 , (LocalView_p2r9g_b14_01_003b2d50_tmp6 *) ((__INTPTR_TYPE__) (((u8 *) target_ptr) - ((u8 *) aux_ptr))));

  handle_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)) + (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1]) * 8))) == handle_ptr)
  {
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr5, handle_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1] + handle_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)->ptr_0 , (void *) temp_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)->ptr_0 , (void *) handle_ptr);
  }
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)) == ((void *) (((u8 *) link_ptr) + (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, link_ptr->ptr_4))) * 8))))
  {
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98)->ptr_0);
    GT_STORE_P(link_ptr->ptr_4 , (LocalView_p2r9g_b14_01_003b2d50_ptr3 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, link_ptr->ptr_4))) + ((u32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98))[1]))));
    GT_STORE_P(link_ptr->ptr_0 , (void *) temp_ptr);
  }
  else
  {
    GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, frame.slot_98));
  }
  GT_STORE_P(item_ptr->ptr_14 , (void *) link_ptr);
  label_15:
  link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, item_ptr->ptr_14);

  if (link_ptr == 0)
  {
    label_16:
    GT_STORE_P(frame.slot_a0 , 0);

    goto label_19;
  }
  entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
  handle_ptr = (void *) link_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_50);
  label_17:
  cursor = (void *) GT_LOAD_P(void, entry_ptr->voidptr_4);

  if (scan_ptr <= cursor)
    goto label_18;
  link_ptr = (void *) entry_ptr;
  goto label_12;
  label_23:
  aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1]);

  label_22:
  GT_STORE_P(object_ptr->ptr_20 , (LocalView_p2r9g_b14_01_003b2d50_tmp6 *) ((__INTPTR_TYPE__) (((u8 *) target_ptr) - ((u8 *) aux_ptr))));

  handle_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)) + (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1]) * 8))) == handle_ptr)
  {
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr5, handle_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1] + handle_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)->ptr_0 , (void *) temp_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)->ptr_0 , (void *) handle_ptr);
  }
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)) == ((void *) (((u8 *) link_ptr) + (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, link_ptr->ptr_4))) * 8))))
  {
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr8, GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4)->ptr_0);
    GT_STORE_P(link_ptr->ptr_4 , (LocalView_p2r9g_b14_01_003b2d50_ptr3 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, link_ptr->ptr_4))) + ((u32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4))[1]))));
    GT_STORE_P(link_ptr->ptr_0 , (void *) temp_ptr);
  }
  else
  {
    GT_STORE_P(link_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr3, frame.slot_a4));
  }
  GT_STORE_P(object_ptr->ptr_14 , (void *) link_ptr);
  label_24:
  link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr7, object_ptr->ptr_14);

  handle_ptr = (void *) link_ptr;
  if (link_ptr == 0)
  {
    label_25:
    GT_STORE_P(frame.slot_a0 , 0);

    goto label_28;
  }
  label_26:
  entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b2d50_ptr2, link_ptr->ptr_0);

  scan_ptr = (void *) GT_LOAD_P(void, entry_ptr->voidptr_4);
  if (cursor <= scan_ptr)
    goto label_27;
  goto label_21;
}
