/* GT PSP EBOOT 0x002a11e0 - leaf helper */
#include "p3_alclean_04.h"
void *p3al_p3_alclean_04_002a11e0(void *value, Arg2Object_9eba0d *object2, Arg2Object_9eba0d *object3)
{
  Frame_002a11e0 frame;
  s32 offset;
  u8 *aux_ptr;
  LocalView_p3_alclean_04_002a11e0_ptr2 *object_ptr;
  LocalView_p3_alclean_04_002a11e0_ptr3 *item_ptr;
  s8 *temp_ptr;
  s8 *call_ptr;
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + (-0xc)))) == 0)
  {
    FUN_b3b3_00384f44(value, object3);
  }
  else
  {
    offset = FUN_73c9_002a03cc(object3);
    if (offset == 0)
    {
      call_ptr = GT_LOAD_P(void, object2->voidptr_0);
      temp_ptr = GT_LOAD_P(void, object3->voidptr_0);
      if (((((s32) (*call_ptr)) - 0x41U) < 0x1a) || ((((s32) (*call_ptr)) - 0x61U) < 0x1a))
      {
        object_ptr = (void *) call_ptr;
        do
        {
          offset = (s32) object_ptr->s8_1;
          if ((9 < (offset - 0x30U)) && ((0x19 < (offset - 0x41U)) && (0x19 < (offset - 0x61U))))
          {
            object_ptr = ((void *) object_ptr) + 2;
            if (offset != 0x3a)
            {
              object_ptr = (void *) call_ptr;
            }
            goto label_1;
          }
          object_ptr = (void *) (&object_ptr->s8_1);
        }
        while (offset != 0);
      }
      object_ptr = (void *) call_ptr;
      label_1:
      if (((((s32) (*temp_ptr)) - 0x41U) < 0x1a) || ((((s32) (*temp_ptr)) - 0x61U) < 0x1a))
      {
        item_ptr = (void *) temp_ptr;
        do
        {
          offset = (s32) item_ptr->s8_1;
          if ((9 < (offset - 0x30U)) && ((0x19 < (offset - 0x41U)) && (0x19 < (offset - 0x61U))))
          {
            if (offset == 0x3a)
            {
              temp_ptr = ((void *) item_ptr) + 2;
            }
            break;
          }
          item_ptr = (void *) (&item_ptr->s8_1);
        }
        while (offset != 0);
      }

      frame.slot_82f[0] = 0;
      aux_ptr = frame.slot_82f;
      if ((*temp_ptr) != '/')
      {
        FUN_003779ac(frame.slot_82f, call_ptr);
        offset = FUN_192f_00331f60(call_ptr);
        aux_ptr = frame.slot_82f + offset;
        if (object_ptr->s8_0 != '\0')
        {
          *aux_ptr = 0x2f;
          aux_ptr = (frame.slot_82f + offset) + 1;
        }
        *aux_ptr = 0;
      }
      FUN_003779ac(aux_ptr, temp_ptr);
      FUN_002a0c64(frame.slot_42f, frame.slot_82f);
      FUN_2b5e_00381eb8(value, frame.slot_42f, &frame.slot_830);
    }
    else
    {
      FUN_b3b3_00384f44(value, object3);
    }
  }
  return value;
}
