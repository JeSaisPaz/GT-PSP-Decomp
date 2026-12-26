/* GT PSP EBOOT 0x0009f22c - leaf helper */
#include "p2r6_b02_00.h"
void p2r6_p2r6_b02_00_0009f22c(Arg0Object_142b4a *value)
{
  u32 *aux_ptr;
  LocalView_p2r6_b02_00_0009f22c_ptr2 *object_ptr;
  u8 *cursor;
  u32 *scan_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  LocalView_p2r6_b02_00_0009f22c_ptr5 *item_ptr;
  value->u32_1c = 0;
  if (value->s32_54 != 0)
  {
    FUN_00148e2c(value->s32_54);
    if (GT_LOAD_P(void, value->voidptr_54) == 0)
    {
      value->u32_54 = 0;
    }
    else
    {
      GT_LOAD_FN(Vcall_0009f22c_1, GT_LOAD_P(Vtable_0009f22c_obj1, ((LocalView_p2r6_b02_00_0009f22c_obj1 *) GT_LOAD_P(void, value->voidptr_54))->ptr_0)->ptr_4)(GT_LOAD_P(void, value->voidptr_54));
      value->u32_54 = 0;
    }
  }
  if (GT_LOAD_P(void, value->voidptr_3c) == 0)
  {
    object_ptr = GT_LOAD_P(void, value->voidptr_44);
  }
  else
  {
    GT_LOAD_FN(Vcall_0009f22c_1, GT_LOAD_P(Vtable_0009f22c_obj2, ((LocalView_p2r6_b02_00_0009f22c_obj2 *) GT_LOAD_P(void, value->voidptr_3c))->ptr_0)->ptr_4)(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x3c))));
    value->u32_3c = 0;
    object_ptr = GT_LOAD_P(void, value->voidptr_44);
  }
  if (object_ptr == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_58);
  }
  else
  {
    GT_LOAD_FN(Vcall_0009f22c_3, GT_LOAD_P(Vtable_0009f22c_ptr2, object_ptr->ptr_0)->ptr_4)(object_ptr, GT_LOAD_P(void, value->voidptr_58));
    value->u32_44 = 0;
    value->u8_40 = 0;
    cursor = GT_LOAD_P(void, value->voidptr_58);
  }
  if (cursor != 0)
  {
    if (GT_LOAD_P(void, value->voidptr_5c) != 0)
    {
      GT_LOAD_FN(Vcall_0009f22c_3, GT_LOAD_P(Vtable_0009f22c_obj3, ((LocalView_p2r6_b02_00_0009f22c_obj3 *) GT_LOAD_P(void, value->voidptr_5c))->ptr_0)->ptr_0)(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x5c))), GT_LOAD_P(void, value->voidptr_58));
      value->u32_5c = 0;
      value->u32_58 = 0;
    }
    value->u32_58 = 0;
    if ((gen_u8_00571f18 == '\0') && ((cursor = FUN_0036041c(gen_arrs8_00571f18), cursor != 0)))
    {
      GT_STORE_P(gen_ptr_00571f20 , (void *) gen_tbl_004be8b0);
      FUN_00360494(gen_arru8_00571f18);
    }
    GT_STORE_P(value->ptr_5c , (void *) ((void *) gen_arru8_00571f20));
  }
  if (GT_LOAD_P(void, value->voidptr_50) == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_10);
  }
  else
  {
    GT_LOAD_FN(Vcall_0009f22c_1, GT_LOAD_P(Vtable_0009f22c_obj4, ((LocalView_p2r6_b02_00_0009f22c_obj4 *) GT_LOAD_P(void, value->voidptr_50))->ptr_0)->ptr_c)(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x50))));
    if (GT_LOAD_P(void, value->voidptr_50) == 0)
    {
      value->u32_50 = 0;
    }
    else
    {
      GT_LOAD_FN(Vcall_0009f22c_1, GT_LOAD_P(Vtable_0009f22c_obj4, ((LocalView_p2r6_b02_00_0009f22c_obj4 *) GT_LOAD_P(void, value->voidptr_50))->ptr_0)->ptr_4)(GT_LOAD_P(void, value->voidptr_50));
      value->u32_50 = 0;
    }
    value->u32_24 = 0;
    value->u32_28 = 0;
    value->u32_2c = 0;
    value->u32_30 = 0;
    cursor = GT_LOAD_P(void, value->voidptr_10);
  }
  if (cursor == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_c);
  }
  else
  {
    thunk_FUN_00360654(value->s32_10);
    value->u32_10 = 0;
    cursor = GT_LOAD_P(void, value->voidptr_c);
  }
  if (cursor == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_20);
  }
  else
  {
    thunk_FUN_00360654((s32) value->u32_c);
    value->u32_c = 0;
    cursor = GT_LOAD_P(void, value->voidptr_20);
  }
  if (cursor == 0)
  {
    scan_ptr = GT_LOAD_P(void, value->voidptr_8);
  }
  else
  {
    thunk_FUN_00360654((s32) value->u32_20);
    value->u32_20 = 0;
    scan_ptr = GT_LOAD_P(void, value->voidptr_8);
  }
  if (scan_ptr == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_4c);
  }
  else
  {
    temp_ptr = (u32 *) (((u8 *) scan_ptr) + ((scan_ptr[-1] * 0x10c) * 4));
    item_ptr = (LocalView_p2r6_b02_00_0009f22c_ptr5 *) (((u8 *) temp_ptr) + (-1072));
    aux_ptr = (void *) item_ptr;
    if (scan_ptr != temp_ptr)
    {
      do
      {
        temp_ptr = aux_ptr;
        (void) scan_ptr;
        item_ptr = ((void *) item_ptr) + (-1072);
        GT_LOAD_FN(Vcall_0009f22c_2, GT_LOAD_P(Vtable_0009f22c_ptr5, *(GT_PTR32(Vtable_0009f22c_ptr5) *) temp_ptr)->ptr_0)(temp_ptr);
        aux_ptr = (u32 *) (((u8 *) temp_ptr) + (-1072));
      }
      while (((void *) temp_ptr) != GT_LOAD_P(void, value->voidptr_8));
    }
    thunk_FUN_1eba_0035dfc0((u32 *) (((u8 *) temp_ptr) + (-16)));
    value->u32_8 = 0;
    cursor = GT_LOAD_P(void, value->voidptr_4c);
  }
  if (cursor == 0)
  {
    cursor = GT_LOAD_P(void, value->voidptr_60);
  }
  else
  {
    thunk_FUN_00360654((u32) (__UINTPTR_TYPE__) cursor);
    value->u32_4c = 0;
    cursor = GT_LOAD_P(void, value->voidptr_60);
  }
  if (cursor == 0)
  {
    value->u32_14 = 0;
  }
  else
  {
    call_ptr = cursor + ((*((s32 *) (cursor + (-4)))) * 0x14);
    if (cursor != call_ptr)
    {
      do
      {
        call_ptr = ((u8 *) call_ptr) + (-0x14);
        thunk_FUN_00128034(call_ptr);
      }
      while (call_ptr != GT_LOAD_P(void, value->voidptr_60));
    }
    thunk_FUN_1eba_0035dfc0((void *) (((u8 *) call_ptr) + (-4)));
    value->u32_60 = 0;
    value->u32_14 = 0;
  }
  return;
}
