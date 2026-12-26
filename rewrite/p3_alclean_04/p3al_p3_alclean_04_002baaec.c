/* GT PSP EBOOT 0x002baaec - leaf helper */
#include "p3_alclean_04.h"
s32 p3al_p3_alclean_04_002baaec(void *value)
{
  s8 offset;
  s32 delta;
  u32 *aux_ptr;
  void *cursor;
  u32 distance;
  u32 stride;
  LocalView_p3_alclean_04_002baaec_ptr2 *object_ptr;
  u32 amount;
  u32 adjustment;
  u32 *temp_ptr;
  FUN_003304e0(value + 0x11c);
  offset = '\0';
  delta = 0;
  adjustment = 0;
  do
  {
    object_ptr = (value + 0x1c) + delta;
    distance = object_ptr->u32_4;
    amount = object_ptr->u32_0;
    offset = offset + '\x01';
    if (distance < amount)
    {
      cursor = GT_LOAD_P(void, object_ptr->voidptr_c);
      delta = distance << 2;
      if (cursor == 0)
      {
        aux_ptr = FUN_0036061c((amount * 0x20) + 4);
        *aux_ptr = amount;
        if (amount != 0)
        {
          distance = 0;
          temp_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
          do
          {
            distance = distance + 1;
            FUN_002d008c(temp_ptr);
            temp_ptr = (u32 *) (((u8 *) temp_ptr) + 32);
          }
          while (amount != distance);
        }
        GT_STORE_P(object_ptr->ptr_8 , (void *) ((u32 *) (((u8 *) aux_ptr) + 4)));
        cursor = FUN_0036061c(object_ptr->u32_0 << 2);
        GT_STORE_P(object_ptr->ptr_c , cursor);
        distance = 0;
        object_ptr->u32_4 = 0;
        if (cursor == 0)
        {
          label_1:
          distance = object_ptr->u32_4;

          cursor = GT_LOAD_P(void, object_ptr->voidptr_c);
          delta = distance << 2;
        }
        else
        {
          amount = object_ptr->u32_8;
          if (amount == 0)
          {
            delta = 0;
          }
          else
          {
            stride = 0;
            if (object_ptr->u32_0 != 0)
            {
              while (1)
              {
                *((u32 *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_c)) + (stride * 4))) = (stride * 0x20) + amount;
                stride = stride + 1;
                if (object_ptr->u32_0 <= stride)
                  break;
                amount = object_ptr->u32_8;
              }

              goto label_1;
            }
            delta = 0;
          }
        }
      }
      delta = *((s32 *) (delta + cursor));
      object_ptr->u32_4 = distance + 1;
      goto label_2;
    }
    delta = (adjustment + 1) * 0x10;
    adjustment = adjustment + 1;
  }
  while (offset != '\x10');
  adjustment = 0x10;
  delta = 0;
  label_2:
  FUN_73c9_0033057c(value + 0x11c);

  if (delta != 0)
  {
    FUN_002d001c(gt_ptr_from_u32(delta), value, adjustment & 0xff);
  }
  return delta;
}
