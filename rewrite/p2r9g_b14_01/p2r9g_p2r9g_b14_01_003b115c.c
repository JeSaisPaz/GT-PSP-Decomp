/* GT PSP EBOOT 0x003b115c - leaf helper */
#include "p2r9g_b14_01.h"
#include "../include/gt_div.h"
Arg0Object_0687a4 *p2r9g_p2r9g_b14_01_003b115c(Arg0Object_0687a4 *object, u32 value2)
{
  Frame_003b115c frame;
  LocalView_p2r9g_b14_01_003b115c_tmp *object_ptr;
  void *cursor;
  u32 offset;
  LocalView_p2r9g_b14_01_003b115c_ptr *item_ptr;
  void *scan_ptr;
  u8 *walk_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b14_01_003b115c_ptr3 *node_ptr;
  LocalView_p2r9g_b14_01_003b115c_ptr4 *record_ptr;
  LocalView_p2r9g_b14_01_003b115c_ptr5 *owner_ptr;
  LocalView_p2r9g_b14_01_003b115c_tmp6 *target_ptr;
  u8 *offset_ptr;
  object_ptr = (void *) FUN_003adf48();
  frame.slot_50 = 0x14;
  target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, object_ptr->ptr_30);
  if (target_ptr == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr, object_ptr->ptr_24);
    label_1:
    item_ptr = (void *) FUN_6769_003add0c(aux_ptr, object_ptr->u32_28, &frame.slot_50, gen_code_003adb40);

    if (GT_LOAD_P(void, object_ptr->voidptr_28) == item_ptr)
    {
      GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, object_ptr->ptr_c));
      label_2:
      if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c) == 0)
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
        GT_STORE_P(frame.slot_44 , (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)))));
        offset_ptr = (u8 *) ((__INTPTR_TYPE__) (((frame.slot_40 + 7U) >> 3) + 1));
        walk_ptr = (void *) ((__UINTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);
        node_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
        if (walk_ptr < offset_ptr)
        {
          label_3:
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44);

          if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) == GT_LOAD_P(void, gen_ptr_00571f70))
          {
            walk_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
            if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) offset_ptr))
            {
              walk_ptr = offset_ptr;
            }
            GT_STORE_P(frame.slot_48 , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) walk_ptr)) << 3));
            if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48) != 0)
            {
              GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) + (gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) >> 1)));
              if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
              {
                fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), &frame.slot_48);
              }
              else
              {
                if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
                {
                  GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48));
                }
                GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 1);
              }
              GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
              ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) walk_ptr);
              GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
              if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
              {
                do
                {
                  node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
                  if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)) < ((void *) node_ptr)))
                  {
                    target_ptr = (void *) ((__UINTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1]);
                    goto label_4;
                  }
                  if (((void *) node_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
                  {
                    if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)))
                    {
                      target_ptr = (void *) ((__UINTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1]);
                      goto label_4;
                    }
                    if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)) < ((void *) node_ptr))
                      goto label_5;
                  }
                  GT_STORE_P(gen_ptr_00571f70 , node_ptr);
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
          GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)->voidptr_0));
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((__INTPTR_TYPE__) (walk_ptr - offset_ptr)));
          GT_STORE_P(frame.slot_44 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) + (((walk_ptr - offset_ptr) * 2) * 4)));
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) offset_ptr);
        }

        GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) offset_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
        if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
        {
          GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
        }
        GT_STORE_P(frame.slot_44 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) + 8));
        GT_STORE_P(gen_ptr_00571f70 , node_ptr);
        label_10:
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) != 0)
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, object_ptr->ptr_4);
          if (node_ptr == GT_LOAD_P(void, object_ptr->voidptr_8))
          {
            fn_str_vector_m_insert_aux_003afb64(object_ptr, node_ptr, &frame.slot_44);
          }
          else
          {
            if (node_ptr == 0)
            {
              target_ptr = 0;
            }
            else
            {
              GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44));
              target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, object_ptr->ptr_4);
            }
            GT_STORE_P(object_ptr->ptr_4 , (void *) (&target_ptr->ptr_4));
          }
          offset = object_ptr->u32_14;
          GT_STORE_P(object_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44));
          object_ptr->u32_18 = object_ptr->s32_18 + offset;
          object_ptr->u32_14 = offset + (offset >> 1);
          node_ptr = (LocalView_p2r9g_b14_01_003b115c_ptr3 *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * gt_udiv((u32) (frame.slot_40 - ((s32) ((__INTPTR_TYPE__) scan_ptr))), (u32) ((__INTPTR_TYPE__) scan_ptr))));
          GT_STORE_P(node_ptr->ptr_0 , 0);
          record_ptr = (LocalView_p2r9g_b14_01_003b115c_ptr4 *) ((__INTPTR_TYPE__) (((u8 *) node_ptr) - ((u8 *) scan_ptr)));
          if (((void *) node_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))
          {
            if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) == record_ptr)
            {
              GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
            }
            else
            {
              while (1)
              {
                GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
                owner_ptr = (LocalView_p2r9g_b14_01_003b115c_ptr5 *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) record_ptr) - (u32) ((s32) ((__INTPTR_TYPE__) scan_ptr)));
                if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) == owner_ptr)
                  break;
                node_ptr = (void *) record_ptr;
                record_ptr = (void *) owner_ptr;
              }

              GT_STORE_P(owner_ptr->ptr_0 , (void *) record_ptr);
            }
          }
        }

        GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, object_ptr->ptr_c));
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c) != 0)
        {
          aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)->voidptr_0);
          goto label_11;
        }
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, object_ptr->ptr_1c);
      }
      else
      {
        aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)->voidptr_0);
        label_11:
        GT_STORE_P(object_ptr->ptr_c , (void *) aux_ptr);

        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, object_ptr->ptr_1c);
      }

      scan_ptr = ((void *) target_ptr) + 1;
      GT_STORE_P(object_ptr->ptr_1c , (void *) scan_ptr);
      if (GT_LOAD_P(void, object_ptr->voidptr_20) < scan_ptr)
      {
        GT_STORE_P(object_ptr->ptr_20 , (void *) scan_ptr);
      }
      node_ptr = 0;
      if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c) == 0)
        goto label_12;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[5] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) GT_LOAD_P(u8, object_ptr->ptr_38));
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[8] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[4] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((LocalView_p2r9g_b14_01_003b115c_ptr3 *) ((__INTPTR_TYPE__) frame.slot_50)));
      GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)->u32_0 = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[2] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[3] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[6] = 0;
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[7] = 0;
      item_ptr = (void *) FUN_003afae4(&object_ptr->ptr_24, item_ptr, &frame.slot_4c);
      GT_STORE_P(object_ptr->ptr_34 , (void *) ((void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr, object_ptr->ptr_24)->voidptr_0)));
      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, item_ptr->ptr_0);
      GT_STORE_P(object_ptr->ptr_30 , (void *) target_ptr);
    }
    else
    {
      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, item_ptr->ptr_0);
      if (target_ptr->s32_10 != frame.slot_50)
      {
        GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, object_ptr->ptr_c));
        goto label_2;
      }
      GT_STORE_P(object_ptr->ptr_30 , (void *) target_ptr);
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, target_ptr->ptr_c);
    if (node_ptr != 0)
    {
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0);
      goto label_13;
    }
    scan_ptr = (void *) ((__INTPTR_TYPE__) (((target_ptr->s32_10 - 1U) & 0xfffffffc) + 4));
    object_ptr = (LocalView_p2r9g_b14_01_003b115c_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp, target_ptr->ptr_14)))));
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
    record_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
    offset_ptr = (u8 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + 7))) >> 3) + 1));
    walk_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
    node_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
    if (walk_ptr < offset_ptr)
    {
      label_14:
      node_ptr = (void *) record_ptr;

      if (record_ptr == GT_LOAD_P(void, gen_ptr_00571f70))
      {
        walk_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
        if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) offset_ptr))
        {
          walk_ptr = offset_ptr;
        }
        GT_STORE_P(frame.slot_44 , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) walk_ptr)) << 3));
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) != 0)
        {
          GT_STORE_P(gen_ptr_00571f74 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f74))) + (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f74))) >> 1))));
          if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
          {
            fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), &frame.slot_44);
          }
          else
          {
            if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
            {
              GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44));
            }
            GT_STORE_P(gen_ptr_00571f60 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f60))) + 1)));
          }
          GT_STORE_P(gen_ptr_00571f78 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f78))))));
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((void *) walk_ptr));
          GT_STORE_P(gen_ptr_00571f7c , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f7c))))));
          if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
          {
            do
            {
              node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
              if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) < ((void *) node_ptr)))
              {
                cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);
                goto label_15;
              }
              if (((void *) node_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
              {
                if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)))
                {
                  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);
                  goto label_15;
                }
                if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) < ((void *) node_ptr))
                  goto label_16;
              }
              GT_STORE_P(gen_ptr_00571f70 , node_ptr);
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
      GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, record_ptr->ptr_0));
    }
    else
    {
      record_ptr->u32_4 = ((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr));
      record_ptr = ((void *) record_ptr) + (((((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr))) * 2) * 4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) ((void *) offset_ptr));
    }

    GT_STORE_P(gen_ptr_00571f7c , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f7c))))));
    if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
    {
      GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
    }
    GT_STORE_P(frame.slot_48 , (void *) (((void *) record_ptr) + 8));
    GT_STORE_P(gen_ptr_00571f70 , node_ptr);
    label_21:
    if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48) != 0)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, target_ptr->ptr_4);
      if (node_ptr == GT_LOAD_P(void, target_ptr->voidptr_8))
      {
        fn_str_vector_m_insert_aux_003afb64(target_ptr, node_ptr, &frame.slot_48);
      }
      else
      {
        if (node_ptr == 0)
        {
          cursor = 0;
        }
        else
        {
          GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48));
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, target_ptr->ptr_4);
        }
        GT_STORE_P(target_ptr->ptr_4 , (void *) (cursor + 4));
      }
      offset = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp, target_ptr->ptr_14));
      GT_STORE_P(target_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48));
      GT_STORE_P(target_ptr->ptr_18 , (void *) (GT_LOAD_P(void, target_ptr->voidptr_18) + offset));
      GT_STORE_P(target_ptr->ptr_14 , (LocalView_p2r9g_b14_01_003b115c_tmp *) ((__INTPTR_TYPE__) (offset + (offset >> 1))));
      node_ptr = (LocalView_p2r9g_b14_01_003b115c_ptr3 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * gt_udiv((u32) (((u8 *) object_ptr) - ((u8 *) scan_ptr)), (u32) ((__INTPTR_TYPE__) scan_ptr)))));
      GT_STORE_P(node_ptr->ptr_0 , 0);
      record_ptr = (LocalView_p2r9g_b14_01_003b115c_ptr4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) node_ptr)) - ((s32) ((__INTPTR_TYPE__) scan_ptr))));
      if (((void *) node_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))
      {
        owner_ptr = (void *) record_ptr;
        if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)) != record_ptr)
        {
          while (1)
          {
            GT_STORE_P(owner_ptr->ptr_0 , (void *) node_ptr);
            record_ptr = (LocalView_p2r9g_b14_01_003b115c_ptr4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) owner_ptr)) - ((s32) ((__INTPTR_TYPE__) scan_ptr))));
            node_ptr = (void *) owner_ptr;
            if (((void *) record_ptr) == GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))
              break;
            owner_ptr = (void *) record_ptr;
          }

        }
        GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
      }
    }

    label_22:
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, target_ptr->ptr_c);

    if (node_ptr != 0)
    {
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0);
      goto label_13;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp, target_ptr->ptr_1c);
  }
  else
  {
    if (target_ptr->s32_10 != 0x14)
    {
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr, object_ptr->ptr_24);
      goto label_1;
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, target_ptr->ptr_c);
    if (node_ptr == 0)
    {
      object_ptr = (LocalView_p2r9g_b14_01_003b115c_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp, target_ptr->ptr_14))) * 0x14));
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
      GT_STORE_P(frame.slot_44 , (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)))));
      offset_ptr = (u8 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) ((u32) ((__UINTPTR_TYPE__) object_ptr)) + 7U)) >> 3) + 1));
      walk_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);
      node_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
      if (walk_ptr < offset_ptr)
      {
        label_23:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44);

        if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) == GT_LOAD_P(void, gen_ptr_00571f70))
        {
          walk_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
          if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) offset_ptr))
          {
            walk_ptr = offset_ptr;
          }
          GT_STORE_P(frame.slot_4c , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) walk_ptr)) << 3));
          if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c) != 0)
          {
            GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) + (gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) >> 1)));
            if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
            {
              fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), &frame.slot_4c);
            }
            else
            {
              if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
              {
                GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c));
              }
              GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 4);
            }
            GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
            ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((void *) walk_ptr));
            GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
            if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
            {
              do
              {
                node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
                if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))) && (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c) < node_ptr))
                {
                  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1]);
                  goto label_24;
                }
                if (((void *) node_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
                {
                  if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)))
                  {
                    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1]);
                    goto label_24;
                  }
                  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c) < node_ptr)
                    goto label_25;
                }
                GT_STORE_P(gen_ptr_00571f70 , node_ptr);
              }
              while (1);
            }
            goto label_26;
          }
          goto label_27;
        }
        goto label_28;
      }
      label_29:
      if (walk_ptr == offset_ptr)
      {
        GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)->voidptr_0));
      }
      else
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((LocalView_p2r9g_b14_01_003b115c_ptr4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr))))));
        GT_STORE_P(frame.slot_44 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) + (u32) ((((s32) ((__INTPTR_TYPE__) walk_ptr)) - ((s32) ((__INTPTR_TYPE__) offset_ptr))) * 8)));
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1] = (u32) (__UINTPTR_TYPE__) (void *) ((void *) ((void *) offset_ptr));
      }

      GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) offset_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
      if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
      {
        GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
      }
      GT_STORE_P(frame.slot_44 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) + 8));
      GT_STORE_P(gen_ptr_00571f70 , node_ptr);
      label_30:
      if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) != 0)
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, target_ptr->ptr_4);
        if (node_ptr == GT_LOAD_P(void, target_ptr->voidptr_8))
        {
          fn_str_vector_m_insert_aux_003afb64(target_ptr, node_ptr, &frame.slot_44);
        }
        else
        {
          if (node_ptr == 0)
          {
            cursor = 0;
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44));
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, target_ptr->ptr_4);
          }
          GT_STORE_P(target_ptr->ptr_4 , (void *) (cursor + 4));
        }
        scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp, target_ptr->ptr_14);
        GT_STORE_P(target_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44));
        GT_STORE_P(target_ptr->ptr_18 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_18))) + ((u32) ((__UINTPTR_TYPE__) scan_ptr)))));
        GT_STORE_P(target_ptr->ptr_14 , gt_ptr_from_u32(gt_u32_from_ptr((u8 *) scan_ptr) + (gt_u32_from_ptr(scan_ptr) >> 1)));
        node_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) + (((((u32) ((__UINTPTR_TYPE__) object_ptr)) - 0x14U) / 0x14U) * 0x14));
        GT_STORE_P(node_ptr->ptr_0 , 0);
        record_ptr = (void *) (((u8 *) node_ptr) + (-20));
        if (((void *) node_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))
        {
          if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) == record_ptr)
          {
            GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
          }
          else
          {
            while (1)
            {
              GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
              owner_ptr = (void *) (((u8 *) record_ptr) + (-20));
              if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) == owner_ptr)
                break;
              node_ptr = (void *) record_ptr;
              record_ptr = (void *) owner_ptr;
            }

            GT_STORE_P(owner_ptr->ptr_0 , (void *) record_ptr);
          }
        }
      }

      goto label_22;
    }
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0);
    label_13:
    GT_STORE_P(target_ptr->ptr_c , (void *) aux_ptr);

    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp, target_ptr->ptr_1c);
  }
  scan_ptr = (void *) (((u8 *) object_ptr) + 1);
  GT_STORE_P(target_ptr->ptr_1c , (void *) scan_ptr);
  if (GT_LOAD_P(void, target_ptr->voidptr_20) < scan_ptr)
  {
    GT_STORE_P(target_ptr->ptr_20 , (void *) scan_ptr);
  }
  label_12:
  node_ptr->u32_10 = 0;

  node_ptr->u32_c = value2;
  GT_STORE_P(node_ptr->ptr_0 , 0);
  node_ptr->u32_4 = 0;
  node_ptr->u32_8 = 0;
  GT_STORE_P(object->ptr_0 , (void *) node_ptr);
  node_ptr->u32_10 = node_ptr->u32_10 + 1;
  return object;
  label_5:
  target_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1]);

  label_4:
  GT_STORE_P(gen_ptr_00571f7c , GT_LOAD_P(void, gen_ptr_00571f7c) + (-((s32) ((__INTPTR_TYPE__) target_ptr))));

  node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)) + (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1]) * 8))) == node_ptr)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1] + node_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)->ptr_0 , (void *) aux_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)->ptr_0 , (void *) node_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48) == (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8)))
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48)->ptr_0);
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = (u32) (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48))[1]);
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), aux_ptr);
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_tmp6, frame.slot_48));
  }
  label_6:
  node_ptr = GT_LOAD_P(void, gen_ptr_00571f70);

  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    label_7:
    GT_STORE_P(frame.slot_44 , 0);

    goto label_10;
  }
  label_8:
  GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0));

  walk_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);
  if (offset_ptr <= walk_ptr)
    goto label_9;
  goto label_3;
  label_16:
  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);

  label_15:
  GT_STORE_P(gen_ptr_00571f7c , GT_LOAD_P(void, gen_ptr_00571f7c) + (-((s32) ((__INTPTR_TYPE__) cursor))));

  node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)) + (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]) * 8))) == node_ptr)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1] + node_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)->ptr_0 , (void *) aux_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)->ptr_0 , (void *) node_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44) == (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8)))
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44)->ptr_0);
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = (u32) (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), aux_ptr);
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44));
  }
  label_17:
  node_ptr = GT_LOAD_P(void, gen_ptr_00571f70);

  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    label_18:
    GT_STORE_P(frame.slot_48 , 0);

    goto label_21;
  }
  label_19:
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0);

  walk_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
  if (offset_ptr <= walk_ptr)
    goto label_20;
  goto label_14;
  label_25:
  cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1]);

  label_24:
  GT_STORE_P(gen_ptr_00571f7c , GT_LOAD_P(void, gen_ptr_00571f7c) + (-((s32) ((__INTPTR_TYPE__) cursor))));

  node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)) + (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1]) * 8)) == node_ptr)
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0);
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1] + node_ptr->u32_4;
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)->ptr_0 , (void *) aux_ptr);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)->ptr_0 , (void *) node_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c) == (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 8)))
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c)->ptr_0);
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = (u32) (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c))[1]);
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), aux_ptr);
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) (void *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, frame.slot_4c));
  }
  label_26:
  node_ptr = GT_LOAD_P(void, gen_ptr_00571f70);

  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    label_27:
    GT_STORE_P(frame.slot_44 , 0);

    goto label_30;
  }
  label_28:
  GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr3, node_ptr->ptr_0));

  walk_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b115c_ptr4, frame.slot_44))[1]);
  if (offset_ptr <= walk_ptr)
    goto label_29;
  goto label_23;
}
