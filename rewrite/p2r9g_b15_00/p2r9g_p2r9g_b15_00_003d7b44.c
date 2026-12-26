/* GT PSP EBOOT 0x003d7b44 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d7b44(Arg0Object_cd63f9 *object, void *value2, s32 value3)
{
  void *aux_ptr;
  Arg0Object_cd63f9 *object_ptr;
  u32 state;
  u32 status;
  Arg0Object_cd63f9 *item_ptr;
  u32 *temp_ptr;
  u32 mode;
  u32 flag;
  u32 kind;
  void *call_ptr;
  s32 offset;
  s32 delta;
  void *data_ptr;
  u8 *object_bytes = (u8 *) object;
  data_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) value2) - object_bytes));
  if (((u32) ((__UINTPTR_TYPE__) data_ptr)) < 0x88)
  {
    return;
  }
  delta = 0;
  call_ptr = value2;
  offset = value3;
  if (value3 != 0)
  {
    do
    {
      object_ptr = ((void *) object) + (((((((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 3) - (((u32) ((__UINTPTR_TYPE__) data_ptr)) >> 0x1f)) >> 1) * 2) * 4);
      flag = object->u32_4;
      status = object_ptr->u32_4;
      mode = object->u32_0;
      state = object_ptr->u32_0;
      offset = offset + (-1);
      temp_ptr = (void *) (((u8 *) call_ptr) + (-8));
      item_ptr = (void *) temp_ptr;
      if (((s32) flag) < ((s32) status))
      {
        label_1:
        kind = *((u32 *) (((u8 *) call_ptr) + (-4)));

        if (((s32) status) < ((s32) kind))
        {
          label_2:
          item_ptr = object_ptr;

          goto label_3;
        }
        if ((status == kind) && (state < (*((u32 *) (((u8 *) call_ptr) + (-8))))))
        {
          item_ptr = object_ptr;
          goto label_3;
        }
        if (((s32) flag) < ((s32) kind))
          goto label_3;
        if (flag == kind)
        {
          if (mode < (*((u32 *) (((u8 *) call_ptr) + (-8)))))
            goto label_3;
          state = object->u32_4;
          item_ptr = object;
        }
        else
        {
          state = object->u32_4;
          item_ptr = object;
        }
      }
      else
      {
        if (flag == status)
        {
          if (mode < state)
            goto label_1;
          kind = *((u32 *) (((u8 *) call_ptr) + (-4)));
        }
        else
        {
          kind = *((u32 *) (((u8 *) call_ptr) + (-4)));
        }
        item_ptr = object;
        if (((s32) kind) <= ((s32) flag))
        {
          if ((flag == kind) && (mode < (*temp_ptr)))
          {
            state = object->u32_4;
            goto label_4;
          }
          if (((s32) status) < ((s32) kind))
          {
            item_ptr = (void *) temp_ptr;
          }
          else
            if (status == kind)
          {
            if ((*temp_ptr) <= state)
              goto label_2;
            item_ptr = (void *) temp_ptr;
          }
          else
          {
            item_ptr = object_ptr;
          }
        }
        label_3:
        state = item_ptr->u32_4;

      }
      label_4:
      value2 = (void *) FUN_003d77d4(object, call_ptr, item_ptr->u32_0, state);

      p2r9g_p2r9g_b15_00_003d7b44(value2, call_ptr, offset);
      data_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) value2) - object_bytes));
      delta = delta + 1;
      if (((u32) ((__UINTPTR_TYPE__) data_ptr)) < 0x88)
      {
        return;
      }
      call_ptr = value2;
    }
    while (delta != value3);
  }
  FUN_003d7a80(object, value2, value2);
  return;
}
