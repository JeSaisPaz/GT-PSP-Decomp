/* GT PSP EBOOT 0x00177c08 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_00177c08(Arg0Object_138779 *value)
{
  u8 state;
  u32 result;
  u32 *aux_ptr;
  s32 offset;
  s32 delta;
  u32 *temp_ptr;
  u32 distance;
  u32 status;
  u32 stride;
  u32 word;
  u32 amount;
  u32 *call_ptr;
  u32 adjustment;
  LocalView_p2r9g_b05_00_00177c08_ptr4 *object_ptr;
  u32 *data_ptr;
  u32 increment;
  u32 call_result;
  object_ptr = (void *) (&value->s32_74);
  result = FUN_001d1b30();
  FUN_00177b18(value, result);
  data_ptr = (void *) GT_LOAD_P(void, value->voidptr_7c);
  if (((void *) data_ptr) == GT_LOAD_P(void, value->voidptr_84))
  {
    delta = value->s32_80 + ((value->s32_7c - value->s32_74) * 8);
    increment = value->u32_80;
    stride = 0x3f;
    if (delta != value->s32_78)
    {
      stride = ((delta - value->s32_78) * 2) + 0x1f;
    }
    aux_ptr = (void *) FUN_00257c20((stride >> 5) * 4, 4);
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    distance = value->u32_78;
    delta = (increment + ((((u8 *) data_ptr) - ((u8 *) temp_ptr)) * 8)) - distance;
    call_ptr = aux_ptr;
    if (delta < 1)
    {
      word = *aux_ptr;
      adjustment = 1;
      status = 0;
    }
    else
    {
      word = *aux_ptr;
      offset = 0;
      amount = 0;
      do
      {
        status = 1 << (amount & 0x1f);
        if (((1 << (distance & 0x1f)) & (*temp_ptr)) == 0)
        {
          word = word & (~status);
          *call_ptr = word;
        }
        else
        {
          word = status | word;
          *call_ptr = word;
        }
        distance = distance + 1;
        offset = offset + 1;
        status = amount + 1;
        adjustment = amount + 2;
        if (distance == 0x20)
        {
          temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
          distance = 0;
        }
        if (status == 0x20)
        {
          call_ptr = (u32 *) (((u8 *) call_ptr) + 4);
          word = *call_ptr;
          status = 0;
          adjustment = 1;
        }
        amount = status;
      }
      while (delta != offset);
    }
    temp_ptr = call_ptr;
    if (adjustment == 0x20)
    {
      temp_ptr = (u32 *) (((u8 *) call_ptr) + 4);
      adjustment = 0;
    }
    *call_ptr = (1 << (status & 0x1f)) | word;
    delta = (value->s32_80 + ((value->s32_7c - ((s32) ((__INTPTR_TYPE__) data_ptr))) * 8)) - increment;
    if (0 < delta)
    {
      offset = 0;
      distance = *data_ptr;
      while (1)
      {
        status = 1 << (adjustment & 0x1f);
        if (((1 << (increment & 0x1f)) & distance) == 0)
        {
          *temp_ptr = (*temp_ptr) & (~status);
        }
        else
        {
          *temp_ptr = status | (*temp_ptr);
        }
        increment = increment + 1;
        offset = offset + 1;
        adjustment = adjustment + 1;
        if (increment == 0x20)
        {
          data_ptr = (u32 *) (((u8 *) data_ptr) + 4);
          increment = 0;
        }
        if (adjustment == 0x20)
        {
          temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
          adjustment = 0;
        }
        if (delta == offset)
          break;
        distance = *data_ptr;
      }

    }
    delta = object_ptr->s32_0;
    value->u32_80 = adjustment;
    GT_STORE_P(value->ptr_7c , (void *) ((void *) temp_ptr));
    if (delta != 0)
    {
      thunk_FUN_00331254(delta, (value->s32_84 - delta) & 0xfffffffc, 4);
    }
    GT_STORE_P(value->ptr_84 , (void *) ((void *) (((u8 *) aux_ptr) + ((stride >> 5) * 4))));
    GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) aux_ptr));
    value->u32_78 = 0;
  }
  else
  {
    stride = value->u32_80;
    data_ptr = (void *) GT_LOAD_P(void, value->voidptr_7c);
    delta = stride + 1;
    value->s32_80 = delta;
    if (delta == 0x20)
    {
      value->u32_80 = 0;
      GT_STORE_P(value->ptr_7c , (void *) ((void *) (((u8 *) data_ptr) + 4)));
    }
    *data_ptr = (1 << (stride & 0x1f)) | (*data_ptr);
  }
  while (1)
  {
    offset = value->s32_80 + (-1);
    delta = value->s32_80 + 0x1e;
    if ((-1) < offset)
    {
      delta = offset;
    }
    stride = GenSrem(offset, 0x20);
    data_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_7c)) + ((delta >> 5) * 4));
    if (((s32) stride) < 0)
    {
      stride = stride + 0x20;
      data_ptr = (u32 *) (((u8 *) data_ptr) + (-4));
    }
    if (((1 << (stride & 0x1f)) & (*data_ptr)) == 0)
      break;
    FUN_001776e4(value);
    fn_str_mwatcher_e28b_00177800(value);
    state = value->u8_88;
    if (state == '\0')
    {
      FUN_00175c60(value);
      FUN_00173318(value);
      state = value->u8_88;
    }
    if (state != '\0')
    {
      FUN_00177b68(value);
    }
    FUN_af41_00316844();
  }

  delta = value->s32_80 + (-1);
  value->s32_80 = delta;
  if (delta == (-1))
  {
    value->u32_80 = 0x1f;
    value->s32_7c = value->s32_7c + (-4);
  }
  call_result = FUN_001d1b30();
  FUN_00177b18(value, call_result);
  if (((object_ptr->s32_0 == value->s32_7c) && (value->s32_78 == value->s32_80)) && ((delta = FUN_00174574(value), 0 < delta)))
  {
    FUN_0017451c(value);
    return;
  }
  return;
}
