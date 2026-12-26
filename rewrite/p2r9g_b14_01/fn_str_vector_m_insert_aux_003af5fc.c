/* GT PSP EBOOT 0x003af5fc - leaf helper */
#include "p2r9g_b14_01.h"
void fn_str_vector_m_insert_aux_003af5fc(Arg0Object_be9042 *object, u32 *object2, u32 *object3)
{
  Frame_003af5fc frame;
  u32 state;
  s32 status;
  LocalView_p2r9g_b14_01_003af5fc_ptr *object_ptr;
  s32 mode;
  LocalView_p2r9g_b14_01_003af5fc_ptr2 *item_ptr;
  void *cursor;
  u32 flag;
  u8 *aux_ptr;
  LocalView_p2r9g_b14_01_003af5fc_ptr4 *node_ptr;
  u32 word;
  u8 *scan_ptr;
  u8 *temp_ptr;
  u32 *call_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003af5fc_ptr2, object->ptr_4);
  if (item_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    if (item_ptr == 0)
    {
      cursor = 0;
    }
    else
    {
      item_ptr->u32_0 = ((u32 *) item_ptr)[-1];
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003af5fc_ptr2, object->ptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 4));
    word = *object3;
    FUN_fix7dea33_00375bac(((u8 *) cursor) - ((((u8 *) (cursor + (-4))) - ((u8 *) object2)) & 0xfffffffcU), object2, (u32) (((((u8 *) (cursor + (-4))) - ((u8 *) object2)) & 0xfffffffcU)));
    *object2 = word;
    return;
  }
  state = (((s32) ((__INTPTR_TYPE__) item_ptr)) - object->s32_0) >> 2;
  if (state == 0x3fffffff)
  {
    state = FUN_73c9_00356ddc(gen_str_0049ca48);
  }
  flag = 1;
  if (state != 0)
  {
    flag = state << 1;
    cursor = (void *) ((__INTPTR_TYPE__) (-4));
    if (flag < state)
      goto label_1;
  }
  cursor = (void *) ((__INTPTR_TYPE__) (flag << 2));
  label_1:
  if ((gen_u8_00571f50 == '\0') && ((status = FUN_0036041c(GT_LOAD_P(void, gen_ptr_004b2058)), status != 0)))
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
    FUN_00360494(GT_LOAD_P(void, gen_ptr_004b2058));
    FUN_00373b1c(gen_code_000b4234);
  }

  item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
  temp_ptr = (u8 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) (cursor + 7U))) >> 3) + 1));
  aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
  object_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
  while (aux_ptr < temp_ptr)
  {
    object_ptr = (void *) item_ptr;
    if (GT_LOAD_P(void, gen_ptr_00571f70) == item_ptr)
    {
      aux_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
      if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) temp_ptr))
      {
        aux_ptr = temp_ptr;
      }
      GT_STORE_P(frame.slot_3c[0] , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) aux_ptr)) << 3));
      if (GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]) == 0)
      {
        item_ptr = 0;
        goto label_2;
      }
      GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) + (gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) >> 1)));
      if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
      {
        fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), frame.slot_3c);
      }
      else
      {
        if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
        {
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]));
        }
        GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 1);
      }
      GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))[1], (void *) ((void *) aux_ptr));
      GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
      {
        label_3:
        item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));

        if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])) < ((void *) item_ptr)))
        {
          label_4:
          status = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))[1];

          goto label_5;
        }
        if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) item_ptr))
        {
          GT_STORE_P(gen_ptr_00571f70 , item_ptr);
          goto label_3;
        }
        if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])))
          goto label_4;
        if (((void *) item_ptr) <= ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])))
        {
          GT_STORE_P(gen_ptr_00571f70 , item_ptr);
          goto label_3;
        }
        status = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))[1];
        label_5:
        GT_STORE_P(gen_ptr_00571f7c , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) + (-status));

        item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
        if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])) + ((((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))[1] * 2) * 4))) == item_ptr)
        {
          word = item_ptr->u32_0;
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))[1] + item_ptr->u32_4;
          GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])->u32_0 = word;
        }
        else
        {
          GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])->ptr_0 , (void *) item_ptr);
        }
        if (GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]) == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 2))))
        {
          word = GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0])->u32_0;
          ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]))[1];
          *((u32 *) GT_LOAD_P(void, gen_ptr_00571f70)) = word;
        }
        else
        {
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003af5fc_1, frame.slot_3c[0]));
        }
      }
      item_ptr = 0;
      object_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
      if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
        goto label_2;
    }
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
  }

  if (temp_ptr == aux_ptr)
  {
    object_ptr->u32_0 = item_ptr->u32_0;
  }
  else
  {
    item_ptr->u32_4 = aux_ptr - temp_ptr;
    item_ptr = ((void *) item_ptr) + (((aux_ptr - temp_ptr) * 2) * 4);
    GT_STORE_P(item_ptr->ptr_4 , (void *) ((void *) temp_ptr));
  }
  GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) temp_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
  if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
  {
    GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
  }
  item_ptr = ((void *) item_ptr) + 8;
  GT_STORE_P(gen_ptr_00571f70 , object_ptr);
  label_2:
  object_ptr = (void *) FUN_fixc622da_003adcac(GT_LOAD_P(void, object->voidptr_0), object2, item_ptr, frame.slot_3e);

  if (object_ptr != 0)
  {
    object_ptr->u32_0 = *object3;
  }
  call_ptr = (void *) FUN_9ca3_003adcac(object2, GT_LOAD_P(LocalView_p2r9g_b14_01_003af5fc_ptr2, object->ptr_4), ((void *) object_ptr) + 4, &frame.slot_3f);
  FUN_003adc1c(object->s32_0, GT_LOAD_P(LocalView_p2r9g_b14_01_003af5fc_ptr2, object->ptr_4), &frame.slot_40);
  scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  if (scan_ptr != 0)
  {
    if ((gen_u8_00571f50 == '\0') && ((mode = FUN_0036041c(gen_arrs8_00571f50), mode != 0)))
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
    object_ptr = (void *) (scan_ptr + (-8));
    while (1)
    {
      node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
      if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) object_ptr)) && (((void *) object_ptr) < ((void *) node_ptr)))
        break;
      if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) node_ptr))
      {
        GT_STORE_P(gen_ptr_00571f70 , node_ptr);
      }
      else
      {
        if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) object_ptr)) || (((void *) object_ptr) < ((void *) node_ptr)))
          break;
        GT_STORE_P(gen_ptr_00571f70 , node_ptr);
      }
    }

    GT_STORE_P(gen_ptr_00571f7c , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) + (-(*((s32 *) (scan_ptr + (-4))))));
    node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
    if ((((void *) object_ptr) + (((*((s32 *) (scan_ptr + (-4)))) * 2) * 4)) == node_ptr)
    {
      word = node_ptr->u32_0;
      *((s32 *) (scan_ptr + (-4))) = (*((s32 *) (scan_ptr + (-4)))) + node_ptr->u32_4;
      object_ptr->u32_0 = word;
    }
    else
    {
      GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) node_ptr));
    }
    if (object_ptr == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 2))))
    {
      word = object_ptr->u32_0;
      ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + (*((s32 *) (scan_ptr + (-4))));
      *((u32 *) GT_LOAD_P(void, gen_ptr_00571f70)) = word;
    }
    else
    {
      GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), object_ptr);
    }
  }
  GT_STORE_P(object->ptr_8 , (void *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) item_ptr))));
  GT_STORE_P(object->ptr_4 , (void *) call_ptr);
  GT_STORE_P(object->ptr_0 , (void *) ((void *) item_ptr));
  return;
}
