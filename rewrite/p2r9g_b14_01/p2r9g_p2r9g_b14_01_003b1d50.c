/* GT PSP EBOOT 0x003b1d50 - leaf helper */
#include "p2r9g_b14_01.h"
#include "../include/gt_div.h"
Arg0Object_a8a80a *p2r9g_p2r9g_b14_01_003b1d50(Arg0Object_a8a80a *value, Arg1Object_99836e *object2)
{
  Frame_003b1d50 frame;
  u8 word;
  u8 data_word;
  LocalView_p2r9g_b14_01_003b1d50_tmp *object_ptr;
  void *cursor;
  u32 offset;
  LocalView_p2r9g_b14_01_003b1d50_ptr *item_ptr;
  void *scan_ptr;
  u8 *walk_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b14_01_003b1d50_ptr3 *node_ptr;
  LocalView_p2r9g_b14_01_003b1d50_ptr4 *record_ptr;
  LocalView_p2r9g_b14_01_003b1d50_ptr5 *owner_ptr;
  LocalView_p2r9g_b14_01_003b1d50_tmp6 *target_ptr;
  u8 *offset_ptr;
  object_ptr = (void *) FUN_003adf48();
  frame.slot_5c = 4;
  target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, object_ptr->ptr_30);
  if (target_ptr == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr, object_ptr->ptr_24);
    label_1:
    item_ptr = (void *) FUN_6769_003add0c(aux_ptr, object_ptr->u32_28, &frame.slot_5c, gen_code_003adb40);

    if (GT_LOAD_P(void, object_ptr->voidptr_28) == item_ptr)
    {
      GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, object_ptr->ptr_c));
      label_2:
      if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58) == 0)
      {
        scan_ptr = (void *) ((__INTPTR_TYPE__) (((object_ptr->s32_10 - 1U) & 0xfffffffc) + 4));
        frame.slot_40 = ((s32) ((__INTPTR_TYPE__) scan_ptr)) * object_ptr->s32_14;
        if ((gen_u8_00571f50 == '\0') && ((target_ptr = (void *) FUN_4788_0036041c(gen_arrs8_00571f50), target_ptr != 0)))
        {
          GT_STORE_P(gen_ptr_00571f74 , (u8 *) ((__INTPTR_TYPE__) 0x1001));
          GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
          gen_data_00571f6c = 0;
          GT_STORE_P(gen_ptr_00571f60 , 0);
          GT_STORE_P(gen_ptr_00571f64 , 0);
          GT_STORE_P(gen_ptr_00571f70 , (void *) gen_arru8_00571f68);
          GT_STORE_P(gen_ptr_00571f78 , 0);
          GT_STORE_P(gen_ptr_00571f7c , 0);
          GT_STORE_P(gen_ptr_00571f80 , 0);
          gen_data_00571f5c = 0;
          FUN_00360494(gen_arru8_00571f50);
          FUN_00373b1c(gen_code_000b4234);
        }
        GT_STORE_P(frame.slot_50[0] , (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)))));
        offset_ptr = (u8 *) ((__INTPTR_TYPE__) (((frame.slot_40 + 7U) >> 3) + 1));
        walk_ptr = (u8 *) ((__UINTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1]);
        owner_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
        if (walk_ptr < offset_ptr)
        {
          label_3:
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]);

          if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) == GT_LOAD_P(void, gen_ptr_00571f70))
          {
            walk_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
            if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) offset_ptr))
            {
              walk_ptr = offset_ptr;
            }
            GT_STORE_P(frame.slot_54 , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) walk_ptr)) << 3));
            if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54) != 0)
            {
              GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) + (gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) >> 1)));
              if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
              {
                fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), &frame.slot_54);
              }
              else
              {
                if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
                {
                  GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54));
                }
                GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 1);
              }
              GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
              ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) walk_ptr);
              GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
              if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
              {
                do
                {
                  owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
                  if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)) < ((void *) owner_ptr)))
                  {
                    target_ptr = (void *) ((__UINTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1]);
                    goto label_4;
                  }
                  if (((void *) owner_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
                  {
                    if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)))
                    {
                      target_ptr = (void *) ((__UINTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1]);
                      goto label_4;
                    }
                    if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)) < ((void *) owner_ptr))
                      goto label_5;
                  }
                  GT_STORE_P(gen_ptr_00571f70 , owner_ptr);
                }
                while (1);
              }
              goto label_6;
            }
            goto label_7;
          }
          goto label_8;
        }
        label_9:
        if (walk_ptr == offset_ptr)
        {
          GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])->voidptr_0));
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] = walk_ptr - offset_ptr;
          GT_STORE_P(frame.slot_50[0] , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) + (((walk_ptr - offset_ptr) * 2) * 4)));
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) offset_ptr);
        }

        GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) offset_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
        if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
        {
          GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
        }
        GT_STORE_P(frame.slot_50[0] , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) + 8));
        GT_STORE_P(gen_ptr_00571f70 , owner_ptr);
        label_10:
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) != 0)
        {
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, object_ptr->ptr_4);
          if (owner_ptr == GT_LOAD_P(void, object_ptr->voidptr_8))
          {
            fn_str_vector_m_insert_aux_003afb64(object_ptr, owner_ptr, frame.slot_50);
          }
          else
          {
            if (owner_ptr == 0)
            {
              target_ptr = 0;
            }
            else
            {
              GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]));
              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, object_ptr->ptr_4);
            }
            GT_STORE_P(object_ptr->ptr_4 , (void *) (&target_ptr->ptr_4));
          }
          offset = object_ptr->u32_14;
          GT_STORE_P(object_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]));
          object_ptr->u32_18 = object_ptr->s32_18 + offset;
          object_ptr->u32_14 = offset + (offset >> 1);
          owner_ptr = (LocalView_p2r9g_b14_01_003b1d50_ptr5 *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * gt_udiv((u32) (frame.slot_40 - ((s32) ((__INTPTR_TYPE__) scan_ptr))), (u32) ((__INTPTR_TYPE__) scan_ptr))));
          GT_STORE_P(owner_ptr->ptr_0 , 0);
          node_ptr = (LocalView_p2r9g_b14_01_003b1d50_ptr3 *) ((__INTPTR_TYPE__) (((u8 *) owner_ptr) - ((u8 *) scan_ptr)));
          if (owner_ptr != GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))
          {
            if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) == node_ptr)
            {
              GT_STORE_P(node_ptr->ptr_0 , (void *) owner_ptr);
            }
            else
            {
              while (1)
              {
                GT_STORE_P(node_ptr->ptr_0 , (void *) owner_ptr);
                record_ptr = (LocalView_p2r9g_b14_01_003b1d50_ptr4 *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) node_ptr) - (u32) ((s32) ((__INTPTR_TYPE__) scan_ptr)));
                if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) == record_ptr)
                  break;
                owner_ptr = (void *) node_ptr;
                node_ptr = (void *) record_ptr;
              }

              GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
            }
          }
        }

        GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, object_ptr->ptr_c));
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58) != 0)
        {
          aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)->voidptr_0);
          goto label_11;
        }
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, object_ptr->ptr_1c);
      }
      else
      {
        aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)->voidptr_0);
        label_11:
        GT_STORE_P(object_ptr->ptr_c , (void *) aux_ptr);

        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, object_ptr->ptr_1c);
      }

      scan_ptr = ((void *) target_ptr) + 1;
      GT_STORE_P(object_ptr->ptr_1c , (void *) scan_ptr);
      if (GT_LOAD_P(void, object_ptr->voidptr_20) < scan_ptr)
      {
        GT_STORE_P(object_ptr->ptr_20 , (void *) scan_ptr);
      }
      GT_STORE_P(frame.slot_60 , 0);
      if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58) == 0)
        goto label_12;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[5] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) GT_LOAD_P(u8, object_ptr->ptr_38));
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[8] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[4] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((__INTPTR_TYPE__) frame.slot_5c));
      GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)->u32_0 = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[2] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[3] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[6] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[7] = 0;
      item_ptr = (void *) FUN_003afae4(&object_ptr->ptr_24, item_ptr, &frame.slot_58);
      GT_STORE_P(object_ptr->ptr_34 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr, object_ptr->ptr_24)->voidptr_0));
      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, item_ptr->ptr_0);
      GT_STORE_P(object_ptr->ptr_30 , (void *) target_ptr);
    }
    else
    {
      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, item_ptr->ptr_0);
      if (target_ptr->s32_10 != frame.slot_5c)
      {
        GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, object_ptr->ptr_c));
        goto label_2;
      }
      GT_STORE_P(object_ptr->ptr_30 , (void *) target_ptr);
    }
    GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, target_ptr->ptr_c));
    if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60) != 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60)->voidptr_0);
      goto label_13;
    }
    scan_ptr = (void *) ((__INTPTR_TYPE__) (((target_ptr->s32_10 - 1U) & 0xfffffffc) + 4));
    object_ptr = (LocalView_p2r9g_b14_01_003b1d50_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, target_ptr->ptr_14)))));
    if ((gen_u8_00571f50 == '\0') && ((cursor = (void *) FUN_4788_0036041c(gen_arrs8_00571f50), cursor != 0)))
    {
      GT_STORE_P(gen_ptr_00571f74 , (u8 *) ((__INTPTR_TYPE__) 0x1001));
      GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
      gen_data_00571f6c = 0;
      GT_STORE_P(gen_ptr_00571f60 , 0);
      GT_STORE_P(gen_ptr_00571f64 , 0);
      GT_STORE_P(gen_ptr_00571f70 , (void *) gen_arru8_00571f68);
      GT_STORE_P(gen_ptr_00571f78 , 0);
      GT_STORE_P(gen_ptr_00571f7c , 0);
      GT_STORE_P(gen_ptr_00571f80 , 0);
      gen_data_00571f5c = 0;
      FUN_00360494(gen_arru8_00571f50);
      FUN_00373b1c(gen_code_000b4234);
    }
    node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
    offset_ptr = (u8 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + 7))) >> 3) + 1));
    walk_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
    owner_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
    if (walk_ptr < offset_ptr)
    {
      label_14:
      owner_ptr = (void *) node_ptr;

      if (node_ptr == GT_LOAD_P(void, gen_ptr_00571f70))
      {
        walk_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
        if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) offset_ptr))
        {
          walk_ptr = offset_ptr;
        }
        GT_STORE_P(frame.slot_50[0] , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) walk_ptr)) << 3));
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) != 0)
        {
          GT_STORE_P(gen_ptr_00571f74 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f74))) + (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f74))) >> 1))));
          if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
          {
            fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), frame.slot_50);
          }
          else
          {
            if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
            {
              GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]));
            }
            GT_STORE_P(gen_ptr_00571f60 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f60))) + 1)));
          }
          GT_STORE_P(gen_ptr_00571f78 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f78))))));
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) walk_ptr);
          GT_STORE_P(gen_ptr_00571f7c , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f7c))))));
          if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
          {
            do
            {
              owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
              if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))) && (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) < owner_ptr))
              {
                cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1]);
                goto label_15;
              }
              if (((void *) owner_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
              {
                if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])))
                {
                  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1]);
                  goto label_15;
                }
                if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) < owner_ptr)
                  goto label_16;
              }
              GT_STORE_P(gen_ptr_00571f70 , owner_ptr);
            }
            while (1);
          }
          goto label_17;
        }
        goto label_18;
      }
      goto label_19;
    }
    label_20:
    if (walk_ptr == offset_ptr)
    {
      GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, node_ptr->ptr_0));
    }
    else
    {
      node_ptr->u32_4 = ((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr));
      node_ptr = ((void *) node_ptr) + (((((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr))) * 2) * 4);
      GT_STORE_P(node_ptr->ptr_4 , (void *) ((void *) offset_ptr));
    }

    GT_STORE_P(gen_ptr_00571f7c , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f7c))))));
    if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
    {
      GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
    }
    GT_STORE_P(frame.slot_54 , (void *) (((void *) node_ptr) + 8));
    GT_STORE_P(gen_ptr_00571f70 , owner_ptr);
    label_21:
    if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54) != 0)
    {
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, target_ptr->ptr_4);
      if (owner_ptr == GT_LOAD_P(void, target_ptr->voidptr_8))
      {
        fn_str_vector_m_insert_aux_003afb64(target_ptr, owner_ptr, &frame.slot_54);
      }
      else
      {
        if (owner_ptr == 0)
        {
          cursor = 0;
        }
        else
        {
          GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54));
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, target_ptr->ptr_4);
        }
        GT_STORE_P(target_ptr->ptr_4 , (void *) (cursor + 4));
      }
      offset = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, target_ptr->ptr_14));
      GT_STORE_P(target_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54));
      GT_STORE_P(target_ptr->ptr_18 , (void *) (GT_LOAD_P(void, target_ptr->voidptr_18) + offset));
      GT_STORE_P(target_ptr->ptr_14 , (LocalView_p2r9g_b14_01_003b1d50_tmp *) ((__INTPTR_TYPE__) (offset + (offset >> 1))));
      owner_ptr = (LocalView_p2r9g_b14_01_003b1d50_ptr5 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * gt_udiv((u32) (((u8 *) object_ptr) - ((u8 *) scan_ptr)), (u32) ((__INTPTR_TYPE__) scan_ptr)))));
      GT_STORE_P(owner_ptr->ptr_0 , 0);
      node_ptr = (LocalView_p2r9g_b14_01_003b1d50_ptr3 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) owner_ptr)) - ((s32) ((__INTPTR_TYPE__) scan_ptr))));
      if (((void *) owner_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))
      {
        if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)) != node_ptr)
        {
          while (1)
          {
            GT_STORE_P(node_ptr->ptr_0 , (void *) owner_ptr);
            record_ptr = (LocalView_p2r9g_b14_01_003b1d50_ptr4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) node_ptr)) - ((s32) ((__INTPTR_TYPE__) scan_ptr))));
            if (((void *) record_ptr) == GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))
              break;
            owner_ptr = (void *) node_ptr;
            node_ptr = (void *) record_ptr;
          }

          goto label_22;
        }
        GT_STORE_P(node_ptr->ptr_0 , (void *) owner_ptr);
      }
    }

    label_23:
    GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, target_ptr->ptr_c));

    if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60) != 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60)->voidptr_0);
      goto label_13;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, target_ptr->ptr_1c);
  }
  else
  {
    if (target_ptr->s32_10 != 4)
    {
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr, object_ptr->ptr_24);
      goto label_1;
    }
    GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, target_ptr->ptr_c));
    if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60) == 0)
    {
      object_ptr = (LocalView_p2r9g_b14_01_003b1d50_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, target_ptr->ptr_14))) * 4));
      if ((gen_u8_00571f50 == '\0') && ((cursor = (void *) FUN_4788_0036041c(gen_arrs8_00571f50), cursor != 0)))
      {
        GT_STORE_P(gen_ptr_00571f74 , (u8 *) ((__INTPTR_TYPE__) 0x1001));
        GT_STORE_P(gen_ptr_00571f68 , (void *) gen_arru8_00571f68);
        gen_data_00571f6c = 0;
        GT_STORE_P(gen_ptr_00571f60 , 0);
        GT_STORE_P(gen_ptr_00571f64 , 0);
        GT_STORE_P(gen_ptr_00571f70 , (void *) gen_arru8_00571f68);
        GT_STORE_P(gen_ptr_00571f78 , 0);
        GT_STORE_P(gen_ptr_00571f7c , 0);
        GT_STORE_P(gen_ptr_00571f80 , 0);
        gen_data_00571f5c = 0;
        FUN_00360494(gen_arru8_00571f50);
        FUN_00373b1c(gen_code_000b4234);
      }
      GT_STORE_P(frame.slot_50[0] , (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)))));
      offset_ptr = (u8 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) ((u32) ((__UINTPTR_TYPE__) object_ptr)) + 7U)) >> 3) + 1));
      walk_ptr = (u8 *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1]);
      owner_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
      if (walk_ptr < offset_ptr)
      {
        label_24:
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]);

        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) == GT_LOAD_P(void, gen_ptr_00571f70))
        {
          walk_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
          if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) offset_ptr))
          {
            walk_ptr = offset_ptr;
          }
          GT_STORE_P(frame.slot_58 , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) walk_ptr)) << 3));
          if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58) != 0)
          {
            GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) + (gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) >> 1)));
            if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
            {
              fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), &frame.slot_58);
            }
            else
            {
              if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
              {
                GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58));
              }
              GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 4);
            }
            GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
            ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((void *) walk_ptr));
            GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
            if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
            {
              do
              {
                owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
                if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))) && (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58) < owner_ptr))
                {
                  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1]);
                  goto label_25;
                }
                if (((void *) owner_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
                {
                  if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)))
                  {
                    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1]);
                    goto label_25;
                  }
                  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58) < owner_ptr)
                    goto label_26;
                }
                GT_STORE_P(gen_ptr_00571f70 , owner_ptr);
              }
              while (1);
            }
            goto label_27;
          }
          goto label_28;
        }
        goto label_29;
      }
      label_30:
      if (walk_ptr == offset_ptr)
      {
        GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])->voidptr_0));
      }
      else
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] = ((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr));
        GT_STORE_P(frame.slot_50[0] , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) + (u32) ((((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr))) * 8)));
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) offset_ptr);
      }

      GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) offset_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
      if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
      {
        GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
      }
      GT_STORE_P(frame.slot_50[0] , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) + 8));
      GT_STORE_P(gen_ptr_00571f70 , owner_ptr);
      label_31:
      if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) != 0)
      {
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, target_ptr->ptr_4);
        if (owner_ptr == GT_LOAD_P(void, target_ptr->voidptr_8))
        {
          fn_str_vector_m_insert_aux_003afb64(target_ptr, owner_ptr, frame.slot_50);
        }
        else
        {
          if (owner_ptr == 0)
          {
            cursor = 0;
          }
          else
          {
            GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]));
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, target_ptr->ptr_4);
          }
          GT_STORE_P(target_ptr->ptr_4 , (void *) (cursor + 4));
        }
        scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, target_ptr->ptr_14);
        GT_STORE_P(target_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]));
        GT_STORE_P(target_ptr->ptr_18 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_18))) + ((u32) ((__UINTPTR_TYPE__) scan_ptr)))));
        GT_STORE_P(target_ptr->ptr_14 , gt_ptr_from_u32(gt_u32_from_ptr((u8 *) scan_ptr) + (gt_u32_from_ptr(scan_ptr) >> 1)));
        owner_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) + (((((u32) ((__UINTPTR_TYPE__) object_ptr)) - 4U) / 4U) * 4));
        GT_STORE_P(owner_ptr->ptr_0 , 0);
        node_ptr = (void *) (((u8 *) owner_ptr) + (-4));
        if (owner_ptr == GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))
          goto label_23;
        if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) == node_ptr)
        {
          GT_STORE_P(node_ptr->ptr_0 , (void *) owner_ptr);
          goto label_23;
        }
        while (1)
        {
          GT_STORE_P(node_ptr->ptr_0 , (void *) owner_ptr);
          record_ptr = (void *) (((u8 *) node_ptr) + (-4));
          if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) == record_ptr)
            break;
          owner_ptr = (void *) node_ptr;
          node_ptr = (void *) record_ptr;
        }

        label_22:
        GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);

      }

      goto label_23;
    }
    aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60)->voidptr_0);
    label_13:
    GT_STORE_P(target_ptr->ptr_c , (void *) aux_ptr);

    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, target_ptr->ptr_1c);
  }
  scan_ptr = (void *) (((u8 *) object_ptr) + 1);
  GT_STORE_P(target_ptr->ptr_1c , (void *) scan_ptr);
  if (GT_LOAD_P(void, target_ptr->voidptr_20) < scan_ptr)
  {
    GT_STORE_P(target_ptr->ptr_20 , (void *) scan_ptr);
  }
  label_12:
  word = object2->u8_0;

  data_word = object2->u8_1;
  *((u16 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60))) + 2))) = object2->u16_2;
  *((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60)) = word;
  *((u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60))) + 1))) = data_word;
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, value->ptr_4);
  if (owner_ptr == GT_LOAD_P(void, value->voidptr_8))
  {
    fn_str_vector_m_insert_aux_003b0c74(value, owner_ptr, &frame.slot_60);
  }
  else
  {
    if (owner_ptr == 0)
    {
      object_ptr = 0;
    }
    else
    {
      GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_60));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp, value->ptr_4);
    }
    GT_STORE_P(value->ptr_4 , (void *) (((u8 *) object_ptr) + 4));
  }
  return value;
  label_5:
  target_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1]);

  label_4:
  GT_STORE_P(gen_ptr_00571f7c , GT_LOAD_P(void, gen_ptr_00571f7c) + (-((s32) ((__INTPTR_TYPE__) target_ptr))));

  owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)) + (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1]) * 8))) == owner_ptr)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, owner_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1] + owner_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)->ptr_0 , (void *) aux_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)->ptr_0 , (void *) owner_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54) == (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8)))
  {
    aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54)->voidptr_0);
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = (u32) (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54))[1]);
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), aux_ptr);
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_tmp6, frame.slot_54));
  }
  label_6:
  owner_ptr = GT_LOAD_P(void, gen_ptr_00571f70);

  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    label_7:
    GT_STORE_P(frame.slot_50[0] , 0);

    goto label_10;
  }
  label_8:
  GT_STORE_P(frame.slot_50[0] , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, owner_ptr->ptr_0));

  walk_ptr = (u8 *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1]);
  if (offset_ptr <= walk_ptr)
    goto label_9;
  goto label_3;
  label_16:
  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1]);

  label_15:
  GT_STORE_P(gen_ptr_00571f7c , GT_LOAD_P(void, gen_ptr_00571f7c) + (-((s32) ((__INTPTR_TYPE__) cursor))));

  owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])) + (((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] * 8)) == owner_ptr)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, owner_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1] + owner_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])->ptr_0 , (void *) aux_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])->ptr_0 , (void *) owner_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]) == (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8)))
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0])->ptr_0);
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1];
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), aux_ptr);
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]));
  }
  label_17:
  owner_ptr = GT_LOAD_P(void, gen_ptr_00571f70);

  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    label_18:
    GT_STORE_P(frame.slot_54 , 0);

    goto label_21;
  }
  label_19:
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, owner_ptr->ptr_0);

  walk_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
  if (offset_ptr <= walk_ptr)
    goto label_20;
  goto label_14;
  label_26:
  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1]);

  label_25:
  GT_STORE_P(gen_ptr_00571f7c , GT_LOAD_P(void, gen_ptr_00571f7c) + (-((s32) ((__INTPTR_TYPE__) cursor))));

  owner_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)) + (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1]) * 8)) == owner_ptr)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, owner_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1] + owner_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)->ptr_0 , (void *) aux_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)->ptr_0 , (void *) owner_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58) == (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8)))
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58)->ptr_0);
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = (u32) (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58))[1]);
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), aux_ptr);
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_58));
  }
  label_27:
  owner_ptr = GT_LOAD_P(void, gen_ptr_00571f70);

  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    label_28:
    GT_STORE_P(frame.slot_50[0] , 0);

    goto label_31;
  }
  label_29:
  GT_STORE_P(frame.slot_50[0] , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr3, owner_ptr->ptr_0));

  walk_ptr = (u8 *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b1d50_ptr5, frame.slot_50[0]))[1]);
  if (offset_ptr <= walk_ptr)
    goto label_30;
  goto label_24;
}
