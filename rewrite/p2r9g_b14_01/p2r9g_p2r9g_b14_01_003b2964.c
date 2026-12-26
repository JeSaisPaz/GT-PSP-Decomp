/* GT PSP EBOOT 0x003b2964 - leaf helper */
#include "p2r9g_b14_01.h"
LocalView_p2r9g_b14_01_003b2964_ptr2 *p2r9g_p2r9g_b14_01_003b2964(s32 value)
{
  Frame_003b2964 frame;
  s32 state;
  u8 *aux_ptr;
  u32 word;
  LocalView_p2r9g_b14_01_003b2964_ptr2 *object_ptr;
  LocalView_p2r9g_b14_01_003b2964_ptr3 *item_ptr;
  u8 *temp_ptr;
  if ((gen_u8_00571f50 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571f50), state != 0)))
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
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
  temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((value + 7U) >> 3) + 1));
  aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
  item_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
  label_1:
  if (aux_ptr < temp_ptr)
  {
    item_ptr = (void *) object_ptr;
    if (GT_LOAD_P(void, gen_ptr_00571f70) != object_ptr)
      goto label_2;
    aux_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
    if (GT_LOAD_P(void, gen_ptr_00571f74) <= ((void *) temp_ptr))
    {
      aux_ptr = temp_ptr;
    }
    GT_STORE_P(frame.slot_30[0] , (void *) FUN_003274d8(0x10, ((s32) ((__INTPTR_TYPE__) aux_ptr)) << 3));
    if (GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]) != 0)
    {
      GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) + (gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_00571f74)) >> 1)));
      if (GT_LOAD_P(void, gen_ptr_00571f60) == GT_LOAD_P(void, gen_ptr_00571f64))
      {
        fn_str_vector_m_insert_aux_37ba_003ad3d4(gen_arrs32_00571f5c, GT_LOAD_P(void, gen_ptr_00571f60), frame.slot_30);
      }
      else
      {
        if (GT_LOAD_P(void, gen_ptr_00571f60) != 0)
        {
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]));
        }
        GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 1);
      }
      GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1], (void *) ((void *) aux_ptr));
      GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
      {
        do
        {
          object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
          if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])) < ((void *) object_ptr)))
          {
            state = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1];
            goto label_3;
          }
          if (((void *) object_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
          {
            if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])))
            {
              state = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1];
              goto label_3;
            }
            if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])) < ((void *) object_ptr))
              goto label_4;
          }
          GT_STORE_P(gen_ptr_00571f70 , object_ptr);
        }
        while (1);
      }
      goto label_5;
    }
    object_ptr = 0;
  }
  else
  {
    if (temp_ptr == aux_ptr)
    {
      item_ptr->u32_0 = object_ptr->u32_0;
    }
    else
    {
      object_ptr->u32_4 = aux_ptr - temp_ptr;
      object_ptr = ((void *) object_ptr) + (((aux_ptr - temp_ptr) * 2) * 4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) ((void *) temp_ptr));
    }
    GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) temp_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
    if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
    {
      GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
    }
    object_ptr = ((void *) object_ptr) + 8;
    GT_STORE_P(gen_ptr_00571f70 , item_ptr);
  }

  return object_ptr;
  label_4:
  state = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1];

  label_3:
  GT_STORE_P(gen_ptr_00571f7c , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) + (-state));

  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])) + ((((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1] * 2) * 4))) == object_ptr)
  {
    word = object_ptr->u32_0;
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1] + object_ptr->u32_4;
    GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])->u32_0 = word;
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])->ptr_0 , (void *) object_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]) == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 2))))
  {
    word = GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0])->u32_0;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]))[1];
    *((u32 *) GT_LOAD_P(void, gen_ptr_00571f70)) = word;
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b2964_1, frame.slot_30[0]));
  }
  label_5:
  item_ptr = GT_LOAD_P(void, gen_ptr_00571f70);

  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    return 0;
  }
  label_2:
  object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);

  aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
  goto label_1;
}
