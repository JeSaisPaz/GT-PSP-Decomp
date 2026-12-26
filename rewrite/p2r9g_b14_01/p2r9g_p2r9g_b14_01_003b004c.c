/* GT PSP EBOOT 0x003b004c - leaf helper */
#include "p2r9g_b14_01.h"
LocalView_p2r9g_b14_01_003b004c_ptr4 *p2r9g_p2r9g_b14_01_003b004c(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_bb24e4 *value3, Arg3Object_55c485 *object4)
{
  Frame_003b004c frame;
  LocalView_p2r9g_b14_01_003b004c_tmp *object_ptr;
  u32 offset;
  LocalView_p2r9g_b14_01_003b004c_ptr *item_ptr;
  u32 word;
  u32 *aux_ptr;
  u8 *temp_ptr;
  LocalView_p2r9g_b14_01_003b004c_ptr4 *node_ptr;
  u32 result;
  s32 state;
  if ((value2 != 0) || ((result = 1, (value3 != (((void *) value) + 4)) && ((result = 0, GT_LOAD_P(LocalView_p2r9g_b14_01_003b004c_tmp, object4->ptr_0)->f32_8 < GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_1, value3->ptr_10)->f32_8)))))
  {
    result = 1;
  }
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
  item_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
  label_1:
  aux_ptr = (void *) item_ptr;

  item_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
  label_2:
  offset = item_ptr->u32_4;

  if (3 < offset)
  {
    if (offset == 4)
    {
      *aux_ptr = item_ptr->u32_0;
    }
    else
    {
      item_ptr->u32_4 = offset - 4;
      item_ptr = ((void *) item_ptr) + ((s32) (((offset - 4) * 2) * 4));
      item_ptr->u32_4 = 4;
    }
    GT_STORE_P(gen_ptr_00571f7c , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) + 4);
    if (GT_LOAD_P(void, gen_ptr_00571f80) < GT_LOAD_P(void, gen_ptr_00571f7c))
    {
      GT_STORE_P(gen_ptr_00571f80 , GT_LOAD_P(void, gen_ptr_00571f7c));
    }
    node_ptr = ((void *) item_ptr) + 8;
    GT_STORE_P(gen_ptr_00571f70 , aux_ptr);
    if (((void *) item_ptr) == ((u32 *) ((__INTPTR_TYPE__) ((s32) 0xffffffe8))))
      goto label_3;
    goto label_4;
  }
  if (item_ptr == GT_LOAD_P(void, gen_ptr_00571f70))
  {
    state = ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00571f74))) << 3;
    temp_ptr = GT_LOAD_P(void, gen_ptr_00571f74);
    if (GT_LOAD_P(void, gen_ptr_00571f74) < ((void *) ((__INTPTR_TYPE__) 0x5)))
    {
      temp_ptr = (u8 *) ((__INTPTR_TYPE__) 0x4);
      state = 0x20;
    }
    GT_STORE_P(frame.slot_30[0] , (void *) FUN_003274d8(0x10, state));
    if (GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]) != 0)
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
          GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f60)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]));
        }
        GT_STORE_P(gen_ptr_00571f60 , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f60)) + 1);
      }
      GT_STORE_P(gen_ptr_00571f78 , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) temp_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f78)))));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1], (void *) ((void *) temp_ptr));
      GT_STORE_P(gen_ptr_00571f7c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) temp_ptr + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_00571f7c)))));
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff8)))
      {
        do
        {
          item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
          if ((GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))) && (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])) < ((void *) item_ptr)))
          {
            state = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1];
            goto label_5;
          }
          if (((void *) item_ptr) <= GT_LOAD_P(void, gen_ptr_00571f70))
          {
            if (GT_LOAD_P(void, gen_ptr_00571f70) < ((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])))
            {
              state = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1];
              goto label_5;
            }
            if (((void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])) < ((void *) item_ptr))
              goto label_6;
          }
          GT_STORE_P(gen_ptr_00571f70 , item_ptr);
        }
        while (1);
      }
      goto label_7;
    }
    goto label_8;
  }
  goto label_1;
  label_6:
  state = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1];

  label_5:
  GT_STORE_P(gen_ptr_00571f7c , ((u8 *) GT_LOAD_P(void, gen_ptr_00571f7c)) + (-state));

  item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])) + ((((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1] * 2) * 4))) == item_ptr)
  {
    word = item_ptr->u32_0;
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1] + item_ptr->u32_4;
    GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])->u32_0 = word;
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])->ptr_0 , (void *) item_ptr);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]) == ((void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00571f70)) + (((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] * 2))))
  {
    word = GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0])->u32_0;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] = ((u32 *) GT_LOAD_P(void, gen_ptr_00571f70))[1] + ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]))[1];
    *((u32 *) GT_LOAD_P(void, gen_ptr_00571f70)) = word;
  }
  else
  {
    GT_STORE_P(*((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)), (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_NestedView_003b004c_3, frame.slot_30[0]));
  }
  label_7:
  if (GT_LOAD_P(void, gen_ptr_00571f70) == 0)
  {
    label_8:
    node_ptr = 0;

    label_4:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b004c_tmp, object4->ptr_0);

    GT_STORE_P(node_ptr->ptr_10 , (void *) object_ptr);
    if (object_ptr != 0)
    {
      object_ptr->s32_10 = object_ptr->s32_10 + 1;
    }
    label_3:
    FUN_0035b2b8(result, node_ptr, value3, ((void *) value) + 4);

    value->s32_14 = value->s32_14 + 1;
    return node_ptr;
  }

  item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00571f70)));
  aux_ptr = GT_LOAD_P(void, gen_ptr_00571f70);
  goto label_2;
}
