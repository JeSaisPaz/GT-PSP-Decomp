/* GT PSP EBOOT 0x00323c28 - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_00323c28(Arg0Object_6d7365 *value)
{
  u8 result;
  LocalView_p2r9g_b12_00_00323c28_ptr *object_ptr;
  LocalView_p2r9g_b12_00_00323c28_tmp *item_ptr;
  s32 state;
  u32 call_result;
  u32 status;
  u8 *aux_ptr;
  u8 *temp_ptr;
  FUN_00323874(value, value->s32_64 + 6);
  item_ptr = (void *) FUN_9397_003238a0(value, value->u8_58, 1);
  if ((((item_ptr != 0) && ((item_ptr = (void *) FUN_9397_003238a0(value, 2, 2), item_ptr != 0))) && ((item_ptr = (void *) FUN_9397_003238a0(value, value->u16_44 - 0x101, 5), item_ptr != 0))) && ((item_ptr = (void *) FUN_9397_003238a0(value, value->u16_4c - 1, 5), (item_ptr != 0) && ((item_ptr = (void *) FUN_9397_003238a0(value, value->u16_54 - 4, 4), item_ptr != 0)))))
  {
    if (value->u16_54 == 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_34);
      label_1:
      temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_38);

      label_2:
      do
      {
        object_ptr = (void *) aux_ptr;
        if (((void *) object_ptr) == temp_ptr)
        {
          call_result = FUN_00323ae8(value);
          return call_result;
        }
        status = (u32) object_ptr->u8_0;
        item_ptr = (LocalView_p2r9g_b12_00_00323c28_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00323c28_tmp, value->ptr_50)) + (status * 0x10));
        item_ptr = (void *) FUN_9397_003238a0(value, item_ptr->u16_c, (s32) item_ptr->s8_e);
        call_result = 3;
        if (item_ptr == 0)
        {
          return 0;
        }
        if (status == 0x11)
        {
          result = object_ptr->u8_1;
        }
        else
        {
          call_result = 7;
          if ((status != 0x12) && ((call_result = 2, aux_ptr = &object_ptr->u8_1, status != 0x10)))
            goto label_2;
          result = object_ptr->u8_1;
        }
        item_ptr = (void *) FUN_9397_003238a0(value, result, call_result);
        aux_ptr = ((void *) object_ptr) + 2;
      }
      while (item_ptr != 0);

    }
    else
    {
      aux_ptr = (void *) gen_arru8_004dcc64;
      item_ptr = 0;
      result = gen_u8_004dcc64;
      while (1)
      {
        item_ptr = ((void *) item_ptr) + 1;
        state = FUN_003238a0(value, *((u16 *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00323c28_tmp, value->ptr_50)) + (((u32) result) * 0x10)) + 0xe)), 3);
        aux_ptr = aux_ptr + 1;
        if (state == 0)
          break;
        if (((s32) (__INTPTR_TYPE__) ((u32) ((s32) ((u32) value->u16_54)))) <= ((s32) (__INTPTR_TYPE__) item_ptr))
        {
          aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_34);
          goto label_1;
        }
        result = *aux_ptr;
      }

    }
  }
  return 0;
}
