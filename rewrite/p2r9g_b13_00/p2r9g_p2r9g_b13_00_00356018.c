/* GT PSP EBOOT 0x00356018 - leaf helper */
#include "p2r9g_b13_00.h"
u32 p2r9g_p2r9g_b13_00_00356018(Arg0Object_143f29 *value, u32 value2)
{
  u8 state;
  u8 word;
  LocalView_p2r9g_b13_00_00356018_tmp *object_ptr;
  u32 data_word;
  u32 offset;
  u32 field_value;
  u32 status;
  LocalView_p2r9g_b13_00_00356018_tmp6 *item_ptr;
  u8 mode;
  s8 slot;
  u32 flag;
  if (((s32) ((u32) value->u16_208)) < ((s32) value2))
  {
    mode = value->u8_204;
    if (mode == 0xff)
    {
      status = 0xff;
    }
    else
    {
      do
      {
        FUN_00355bc0(value, &value->u8_204, mode);
        FUN_00355d6c(value, mode);
        if (((s32) value2) <= ((s32) ((u32) value->u16_208)))
        {
          state = value->u8_200;
          goto label_1;
        }
        mode = value->u8_204;
      }
      while (mode != 0xff);
      status = 0xff;
    }
  }
  else
  {
    state = value->u8_200;
    label_1:
    flag = (u32) state;

    status = 0;
    item_ptr = (LocalView_p2r9g_b13_00_00356018_tmp6 *) ((__INTPTR_TYPE__) 0xff0);
    if (flag == 0xff)
    {
      object_ptr = ((void *) value) + 0xff0;
    }
    else
    {
      item_ptr = (LocalView_p2r9g_b13_00_00356018_tmp6 *) ((__INTPTR_TYPE__) (flag * 0x10));
      offset = (u32) (*((u16 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) value)))) + 6))));
      status = 0;
      data_word = offset - value2;
      while (((s32) data_word) < 0)
      {
        flag = (u32) (*((u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) value)))) + 3))));
        if (((s32) status) < ((s32) offset))
        {
          status = offset;
        }
        item_ptr = (LocalView_p2r9g_b13_00_00356018_tmp6 *) ((__INTPTR_TYPE__) (flag * 0x10));
        if (flag == 0xff)
        {
          item_ptr = (LocalView_p2r9g_b13_00_00356018_tmp6 *) ((__INTPTR_TYPE__) 0xff0);
          goto label_2;
        }
        offset = (u32) (*((u16 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) value)))) + 6))));
        data_word = offset - value2;
      }

      if (((s32) status) < ((s32) data_word))
      {
        status = data_word;
      }
      label_2:
      object_ptr = (LocalView_p2r9g_b13_00_00356018_tmp *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) value)));

    }
    state = object_ptr->u8_3;
    while (state != 0xff)
    {
      object_ptr = ((void *) value) + (((u32) state) * 0x10);
      offset = (u32) object_ptr->u16_6;
      state = object_ptr->u8_3;
      if (((s32) status) < ((s32) offset))
      {
        status = offset;
      }
    }

    value->u16_208 = (s16) status;
    item_ptr = (LocalView_p2r9g_b13_00_00356018_tmp6 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value) + (u32) (__UINTPTR_TYPE__) item_ptr)));
    if (value2 == item_ptr->u16_6)
    {
      FUN_00355bc0(value, &value->u8_200, flag);
      return flag;
    }
    /* The EBOOT loads the free slot with lb, so its own test for 0xff never holds. */
    slot = value->s8_206;
    status = (u32) slot;
    object_ptr = ((void *) value) + (slot * 0x10);
    value->u8_206 = object_ptr->u8_3;
    word = item_ptr->u8_4;
    field_value = item_ptr->u32_8;
    object_ptr->s8_5 = (s8) flag;
    object_ptr->u8_4 = word;
    state = item_ptr->u8_4;
    object_ptr->u32_8 = field_value;
    object_ptr->s16_6 = (s16) value2;
    if (state != 0)
    {
      *((s8 *) (((u8 *) (((void *) value) + (((u32) state) * 0x10))) + 5)) = slot;
    }
    item_ptr->u32_8 = item_ptr->s32_8 + (value2 * 0x2000);
    item_ptr->s8_4 = slot;
    item_ptr->s16_6 = item_ptr->s16_6 - ((s16) value2);
  }
  return status;
}
