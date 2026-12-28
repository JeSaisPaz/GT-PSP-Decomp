/* GT PSP EBOOT 0x003b03c8 - leaf helper */
#include "p2r9g_b14_01.h"
void fn_str_vector_m_insert_aux_003b03c8(Arg0Object_028934 *object, Arg2Object_c2f779 *object2, Arg2Object_c2f779 *object3)
{
  Frame_003b03c8 frame;
  LocalView_p2r9g_b14_01_003b03c8_tmp *object_ptr;
  u32 state;
  LocalView_p2r9g_b14_01_003b03c8_ptr *item_ptr;
  LocalView_p2r9g_b14_01_003b03c8_ptr2 *node_ptr;
  LocalView_p2r9g_b14_01_003b03c8_tmp6 *record_ptr;
  LocalView_p2r9g_b14_01_003b03c8_tmp4 *owner_ptr;
  u32 status;
  u8 *aux_ptr;
  LocalView_p2r9g_b14_01_003b03c8_tmp6 *target_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b14_01_003b03c8_ptr4 *slot_ptr;
  LocalView_p2r9g_b14_01_003b03c8_ptr5 *entry_ptr;
  u8 *call_ptr;
  LocalView_p2r9g_b14_01_003b03c8_ptr7 *context_ptr;
  LocalView_p2r9g_b14_01_003b03c8_ptr8 *link_ptr;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, object->ptr_4);
  if (((void *) node_ptr) == GT_LOAD_P(void, object->voidptr_8))
  {
    state = (((s32) ((__INTPTR_TYPE__) node_ptr)) - object->s32_0) >> 2;
    if (state == 0x3fffffff)
    {
      state = FUN_73c9_00356ddc(gen_str_0049ca48);
    }
    status = 1;
    if (state != 0)
    {
      status = state << 1;
      frame.slot_40 = -4;
      if (status < state)
        goto label_1;
    }
    frame.slot_40 = status << 2;
    label_1:
    if ((gen_u8_00571f50 == '\0') && ((object_ptr = (void *) FUN_4788_0036041c(GT_LOAD_P(void, gen_ptr_004b2060)), object_ptr != 0)))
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
      FUN_00360494(GT_LOAD_P(void, gen_ptr_004b2060));
      FUN_00373b1c(gen_code_000b4234);
    }

    link_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
    call_ptr = (u8 *) ((__INTPTR_TYPE__) (((frame.slot_40 + 7U) >> 3) + 1));
    aux_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_4);
    if (aux_ptr < call_ptr)
    {
      do
      {
        if (GT_LOAD_P(void, gen_ptr_00571f70) == link_ptr)
        {
          aux_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
          if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) call_ptr))
          {
            aux_ptr = call_ptr;
          }
          GT_STORE_P(frame.slot_4c[0] , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) aux_ptr)) << 3));
          if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]) == 0)
          {
            link_ptr = 0;
            goto label_2;
          }
          GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) + (gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) >> 1)));
          if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
          {
            fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), frame.slot_4c);
          }
          else
          {
            if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
            {
              GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]));
            }
            GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 1);
          }
          GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))[1], (void *) ((void *) aux_ptr));
          GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
          if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
          {
            label_3:
            link_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));

            if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])) < ((void *) link_ptr)))
            {
              label_4:
              object_ptr = (LocalView_p2r9g_b14_01_003b03c8_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))[1]);

              goto label_5;
            }
            if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) link_ptr))
            {
              GT_STORE_P(gen_ptr_00571f70 , link_ptr);
              goto label_3;
            }
            if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])))
              goto label_4;
            if (((void *) link_ptr) <= ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])))
            {
              GT_STORE_P(gen_ptr_00571f70 , link_ptr);
              goto label_3;
            }
            object_ptr = (LocalView_p2r9g_b14_01_003b03c8_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))[1]);
            label_5:
            GT_STORE_P(gen_ptr_00571f7c , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) + (-((s32) ((__INTPTR_TYPE__) object_ptr))));

            link_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
            if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])) + ((((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))[1] * 2) * 4))) == link_ptr)
            {
              temp_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
              ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))[1] + link_ptr->u32_4;
              GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])->ptr_0 , (void *) temp_ptr);
            }
            else
            {
              GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])->ptr_0 , (void *) link_ptr);
            }
            if (GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]) == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 2))))
            {
              temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0])->voidptr_0);
              ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]))[1];
              GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), temp_ptr);
            }
            else
            {
              GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr2, frame.slot_4c[0]));
            }
          }
          link_ptr = 0;
          if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
            goto label_2;
          link_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
          slot_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
        }
        else
        {
          slot_ptr = (void *) link_ptr;
          link_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
        }
        aux_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_4);
      }
      while (aux_ptr < call_ptr);
    }
    else
    {
      slot_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
    }
    if (call_ptr == aux_ptr)
    {
      slot_ptr->u32_0 = link_ptr->u32_0;
    }
    else
    {
      link_ptr->u32_4 = aux_ptr - call_ptr;
      link_ptr = ((void *) link_ptr) + (((aux_ptr - call_ptr) * 2) * 4);
      GT_STORE_P(link_ptr->ptr_4 , (void *) ((void *) call_ptr));
    }
    GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) call_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
    if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
    {
      GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
    }
    link_ptr = ((void *) link_ptr) + 8;
    GT_STORE_P(gen_ptr_00571f70 , slot_ptr);
    label_2:
    node_ptr = (void *) FUN_fixc622da_003ae620(GT_LOAD_P(void, object->voidptr_0), object2, link_ptr, frame.slot_4e);

    if (node_ptr != 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, object3->ptr_0);
      GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);
      if (object_ptr != 0)
      {
        object_ptr->s32_10 = object_ptr->s32_10 + 1;
      }
    }
    object_ptr = (void *) FUN_9ca3_003ae620(object2, GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, object->ptr_4), ((void *) node_ptr) + 4, &frame.slot_4f);
    FUN_6377_fixb64c2a_003ae4b0(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, object->ptr_4), &frame.slot_50);
    record_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    if (record_ptr != 0)
    {
      if ((gen_u8_00571f50 == '\0') && ((owner_ptr = (void *) FUN_4788_0036041c(gen_arrs8_00571f50), owner_ptr != 0)))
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
      slot_ptr = ((void *) record_ptr) + (-8);
      while (1)
      {
        context_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
        if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) slot_ptr)) && (((void *) slot_ptr) < ((void *) context_ptr)))
          break;
        if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) context_ptr))
        {
          GT_STORE_P(gen_ptr_00571f70 , context_ptr);
        }
        else
        {
          if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) slot_ptr)) || (((void *) slot_ptr) < ((void *) context_ptr)))
            break;
          GT_STORE_P(gen_ptr_00571f70 , context_ptr);
        }
      }

      GT_STORE_P(gen_ptr_00571f7c , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) + (-(*((s32 *) (((void *) record_ptr) + (-4))))));
      context_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
      if ((((void *) slot_ptr) + (((*((s32 *) (((u8 *) record_ptr) + (-4)))) * 2) * 4)) == context_ptr)
      {
        temp_ptr = (void *) GT_LOAD_P(void, context_ptr->voidptr_0);
        *((s32 *) (((u8 *) record_ptr) + (-4))) = (*((s32 *) (((u8 *) record_ptr) + (-4)))) + context_ptr->u32_4;
        GT_STORE_P(slot_ptr->ptr_0 , (void *) ((void *) temp_ptr));
      }
      else
      {
        GT_STORE_P(slot_ptr->ptr_0 , (void *) ((void *) context_ptr));
      }
      if (slot_ptr == (GT_LOAD_P(void, gen_ptr_00571f70) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 2)))
      {
        temp_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
        ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + (*((s32 *) (((void *) (((u8 *) record_ptr) + (-4))))));
        GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), temp_ptr);
      }
      else
      {
        GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), slot_ptr);
      }
    }
    GT_STORE_P(object->ptr_4 , (void *) object_ptr);
    object->s32_8 = ((s32) ((__INTPTR_TYPE__) link_ptr)) + frame.slot_40;
    GT_STORE_P(object->ptr_0 , (void *) ((void *) link_ptr));
    return;
  }
  if (node_ptr == 0)
  {
    object_ptr = 0;
  }
  else
  {
    object_ptr = (LocalView_p2r9g_b14_01_003b03c8_tmp *) ((__INTPTR_TYPE__) ((u32 *) node_ptr)[-1]);
    GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);
    if (object_ptr == 0)
    {
      object_ptr = (LocalView_p2r9g_b14_01_003b03c8_tmp *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, object->ptr_4);
    }
    else
    {
      object_ptr->s32_10 = object_ptr->s32_10 + 1;
      object_ptr = (LocalView_p2r9g_b14_01_003b03c8_tmp *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, object->ptr_4);
    }
  }
  record_ptr = (void *) (((void *) object_ptr) + 4);
  GT_STORE_P(object->ptr_4 , (void *) record_ptr);
  link_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, object3->ptr_0);
  if (link_ptr == 0)
  {
    object_ptr = ((void *) object_ptr) + (-4);
  }
  else
  {
    GT_STORE_P(link_ptr->ptr_10 , (void *) (GT_LOAD_P(void, link_ptr->ptr_10) + 1));
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, object->ptr_4);
    object_ptr = (void *) (((u8 *) record_ptr) + (-8));
  }
  object_ptr = (LocalView_p2r9g_b14_01_003b03c8_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) (((u8 *) object_ptr) - ((u8 *) object2)))) >> 2));
  node_ptr = (void *) (((u8 *) record_ptr) + (-4));
  if (object_ptr != 0)
  {
    entry_ptr = (void *) (((u8 *) record_ptr) + (-12));
    record_ptr = 0;
    do
    {
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp4, entry_ptr->ptr_0);
      node_ptr = node_ptr + (-1);
      if (owner_ptr != 0)
      {
        owner_ptr->s32_10 = owner_ptr->s32_10 + 1;
      }
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, node_ptr->ptr_0);
      GT_STORE_P(node_ptr->ptr_0 , (void *) owner_ptr);
      if ((slot_ptr != 0) && ((owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, slot_ptr->ptr_10), GT_STORE_P(slot_ptr->ptr_10 , (void *) (((u8 *) owner_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) owner_ptr) + (-1))) == 0)))
      {
        context_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_c);
        owner_ptr = (void *) FUN_003adf48();
        GT_STORE_P(frame.slot_4c[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, owner_ptr->ptr_34);
        if (target_ptr == 0)
        {
          temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_24);
          label_6:
          item_ptr = (void *) FUN_6769_003add0c(temp_ptr, owner_ptr->u32_28, frame.slot_4c, gen_code_003adb40);

          target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, item_ptr->ptr_0);
          GT_STORE_P(owner_ptr->ptr_34 , (void *) target_ptr);
        }
        else
          if (target_ptr->s32_10 != 4)
        {
          temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_24);
          goto label_6;
        }
        if (context_ptr != 0)
        {
          target_ptr->s32_1c = target_ptr->s32_1c + (-1);
          context_ptr->u32_0 = target_ptr->u32_c;
          GT_STORE_P(target_ptr->ptr_c , (void *) ((void *) context_ptr));
        }
        slot_ptr->u32_c = 0;
        FUN_003adff0(slot_ptr);
        owner_ptr = (void *) FUN_003adf48();
        GT_STORE_P(frame.slot_4c[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, owner_ptr->ptr_34);
        if (target_ptr == 0)
        {
          temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_24);
          label_7:
          item_ptr = (void *) FUN_6769_003add0c(temp_ptr, owner_ptr->u32_28, frame.slot_4c, gen_code_003adb40);

          target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, item_ptr->ptr_0);
          GT_STORE_P(owner_ptr->ptr_34 , (void *) target_ptr);
        }
        else
          if (target_ptr->s32_10 != 0x14)
        {
          temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_24);
          goto label_7;
        }
        if (slot_ptr != 0)
        {
          target_ptr->s32_1c = target_ptr->s32_1c + (-1);
          slot_ptr->u32_0 = target_ptr->u32_c;
          GT_STORE_P(target_ptr->ptr_c , (void *) ((void *) slot_ptr));
        }
      }
      record_ptr = (void *) (((u8 *) record_ptr) + 1);
      entry_ptr = (void *) (((u8 *) entry_ptr) + (-4));
    }
    while (((void *) object_ptr) != record_ptr);
  }
  if (link_ptr == 0)
  {
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, object2->ptr_0);
  }
  else
  {
    GT_STORE_P(link_ptr->ptr_10 , (void *) (GT_LOAD_P(void, link_ptr->ptr_10) + 1));
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, object2->ptr_0);
  }
  GT_STORE_P(object2->ptr_0 , (void *) link_ptr);
  if ((slot_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, slot_ptr->ptr_10), GT_STORE_P(slot_ptr->ptr_10 , (void *) (((u8 *) object_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) object_ptr) + (-1))) == 0)))
  {
    context_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_c);
    object_ptr = (void *) FUN_003adf48();
    GT_STORE_P(frame.slot_4c[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, object_ptr->ptr_34);
    if (record_ptr == 0)
    {
      temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
      label_8:
      node_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, frame.slot_4c, gen_code_003adb40);

      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, node_ptr->ptr_0);
      GT_STORE_P(object_ptr->ptr_34 , (void *) record_ptr);
    }
    else
      if (record_ptr->s32_10 != 4)
    {
      temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
      goto label_8;
    }
    if (context_ptr != 0)
    {
      record_ptr->s32_1c = record_ptr->s32_1c + (-1);
      context_ptr->u32_0 = record_ptr->u32_c;
      GT_STORE_P(record_ptr->ptr_c , (void *) ((void *) context_ptr));
    }
    slot_ptr->u32_c = 0;
    FUN_003adff0(slot_ptr);
    object_ptr = (void *) FUN_003adf48();
    GT_STORE_P(frame.slot_4c[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, object_ptr->ptr_34);
    if (record_ptr == 0)
    {
      temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
      label_9:
      node_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, frame.slot_4c, gen_code_003adb40);

      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, node_ptr->ptr_0);
      GT_STORE_P(object_ptr->ptr_34 , (void *) record_ptr);
    }
    else
      if (record_ptr->s32_10 != 0x14)
    {
      temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
      goto label_9;
    }
    if (slot_ptr != 0)
    {
      record_ptr->s32_1c = record_ptr->s32_1c + (-1);
      slot_ptr->u32_0 = record_ptr->u32_c;
      GT_STORE_P(record_ptr->ptr_c , (void *) ((void *) slot_ptr));
    }
  }
  if (link_ptr == 0)
  {
    return;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp, link_ptr->ptr_10);
  GT_STORE_P(link_ptr->ptr_10 , (void *) (((u8 *) object_ptr) + (-1)));
  if (((__UINTPTR_TYPE__) (((u8 *) object_ptr) + (-1))) != 0)
  {
    return;
  }
  slot_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_c);
  object_ptr = (void *) FUN_003adf48();
  GT_STORE_P(frame.slot_4c[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x4)));
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, object_ptr->ptr_34);
  if (record_ptr == 0)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
    label_10:
    node_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, frame.slot_4c, gen_code_003adb40);

    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, node_ptr->ptr_0);
    GT_STORE_P(object_ptr->ptr_34 , (void *) record_ptr);
  }
  else
    if (record_ptr->s32_10 != 4)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
    goto label_10;
  }
  if (slot_ptr != 0)
  {
    record_ptr->s32_1c = record_ptr->s32_1c + (-1);
    slot_ptr->u32_0 = record_ptr->u32_c;
    GT_STORE_P(record_ptr->ptr_c , (void *) ((void *) slot_ptr));
  }
  link_ptr->u32_c = 0;
  FUN_003adff0(link_ptr);
  object_ptr = (void *) FUN_003adf48();
  GT_STORE_P(frame.slot_4c[0] , (void *) ((u32 *) ((__INTPTR_TYPE__) 0x14)));
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_tmp6, object_ptr->ptr_34);
  if (record_ptr == 0)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
  }
  else
  {
    if (record_ptr->s32_10 == 0x14)
      goto label_11;
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_24);
  }
  node_ptr = (void *) FUN_6769_003add0c(temp_ptr, object_ptr->u32_28, frame.slot_4c, gen_code_003adb40);
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b03c8_ptr8, node_ptr->ptr_0);
  GT_STORE_P(object_ptr->ptr_34 , (void *) record_ptr);
  label_11:
  if (link_ptr != 0)
  {
    record_ptr->s32_1c = record_ptr->s32_1c + (-1);
    link_ptr->u32_0 = record_ptr->u32_c;
    GT_STORE_P(record_ptr->ptr_c , (void *) ((void *) link_ptr));
  }

  return;
}
