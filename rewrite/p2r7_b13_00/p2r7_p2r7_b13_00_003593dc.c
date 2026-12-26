/* GT PSP EBOOT 0x003593dc - leaf helper */
#include "p2r7_b13_00.h"
void p2r7_p2r7_b13_00_003593dc(Arg0Object_a2eb90 *value, void *value2, s32 value3)
{
  u32 offset;
  u32 *aux_ptr;
  u32 *temp_ptr;
  u32 delta;
  s32 distance;
  u32 *call_ptr;
  u32 *data_ptr;
  u32 stride;
  u32 amount;
  LocalView_p2r7_b13_00_003593dc_ptr5 *object_ptr;
  LocalView_p2r7_b13_00_003593dc_ptr6 *item_ptr;
  s32 adjustment;
  void *cursor;
  if (value3 != 0)
  {
    offset = FUN_003582b0(value2);
    if ((value->s32_8 - 1U) < offset)
    {
      amount = offset + 4;
      cursor = GT_LOAD_P(void, value->voidptr_4);
      aux_ptr = FUN_0036061c(amount * 4);
      delta = value->u32_8;
      if (delta != 0)
      {
        call_ptr = GT_LOAD_P(void, value->voidptr_4);
        stride = 0;
        temp_ptr = aux_ptr;
        do
        {
          stride = stride + 1;
          *temp_ptr = *call_ptr;
          call_ptr = (u32 *) (((u8 *) call_ptr) + 4);
          temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        }
        while (stride < delta);
      }
      if (delta < amount)
      {
        temp_ptr = (u32 *) (((u8 *) aux_ptr) + (delta * 4));
        adjustment = 0;
        do
        {
          adjustment = adjustment + 1;
          *temp_ptr = 0;
          temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        }
        while (adjustment != (amount - delta));
      }
      adjustment = value->s32_c;
      temp_ptr = FUN_0036061c(amount * 4);
      delta = value->u32_8;
      if (delta != 0)
      {
        data_ptr = GT_LOAD_P(void, value->voidptr_c);
        stride = 0;
        call_ptr = temp_ptr;
        do
        {
          stride = stride + 1;
          *call_ptr = *data_ptr;
          data_ptr = (u32 *) (((u8 *) data_ptr) + 4);
          call_ptr = (u32 *) (((u8 *) call_ptr) + 4);
        }
        while (stride < delta);
      }
      if (delta < amount)
      {
        call_ptr = (u32 *) (((u8 *) temp_ptr) + (delta * 4));
        distance = 0;
        do
        {
          distance = distance + 1;
          *call_ptr = 0;
          call_ptr = (u32 *) (((u8 *) call_ptr) + 4);
        }
        while ((amount - delta) != distance);
        value->u32_8 = amount;
      }
      else
      {
        value->u32_8 = amount;
      }
      GT_STORE_P(value->ptr_4 , (void *) ((void *) aux_ptr));
      GT_STORE_P(value->ptr_c , (void *) ((void *) temp_ptr));
      if (cursor != 0)
      {
        thunk_FUN_00360654(cursor);
      }
      if (adjustment != 0)
      {
        thunk_FUN_a7cb_0035dfc0(adjustment);
      }
    }
    thunk_FUN_0035c804(value3 + 4, 1);
    item_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (offset * 4));
    object_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
    if ((object_ptr == 0) || ((cursor = FUN_0035c804(((void *) object_ptr) + 4, 0xffffffff), cursor != ((void *) 1))))
    {
      offset = value->u32_8;
    }
    else
    {
      GT_LOAD_FN(Vcall_003593dc_1, GT_LOAD_P(Vtable_003593dc_ptr5, object_ptr->ptr_0)->ptr_4)(object_ptr);
      offset = value->u32_8;
    }
    item_ptr->s32_0 = value3;
    if (offset != 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_c);
      delta = 0;
      adjustment = 0;
      do
      {
        object_ptr = (void *) GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + adjustment)));
        if (object_ptr != 0)
        {
          cursor = FUN_0035c804(((void *) object_ptr) + 4, 0xffffffff);
          if (cursor == ((void *) 1))
          {
            GT_LOAD_FN(Vcall_003593dc_1, GT_LOAD_P(Vtable_003593dc_ptr5, object_ptr->ptr_0)->ptr_4)(object_ptr);
            cursor = GT_LOAD_P(void, value->voidptr_c);
          }
          else
          {
            cursor = GT_LOAD_P(void, value->voidptr_c);
          }
          offset = value->u32_8;
          *((u32 *) (cursor + adjustment)) = 0;
        }
        delta = delta + 1;
        adjustment = delta * 4;
      }
      while (delta < offset);
    }
  }
  return;
}
