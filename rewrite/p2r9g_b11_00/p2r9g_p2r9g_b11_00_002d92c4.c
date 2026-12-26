/* GT PSP EBOOT 0x002d92c4 - leaf helper */
#include "p2r9g_b11_00.h"
s32 p2r9g_p2r9g_b11_00_002d92c4(Arg0Object_b293d0 *object, Arg1Object_cee002 *value2, void *value3)
{
  Frame_002d92c4 frame;
  LocalView_p2r9g_b11_00_002d92c4_tmp *object_ptr;
  u8 *aux_ptr;
  s32 state;
  s32 offset;
  s32 delta;
  s32 distance;
  FUN_002d92ac(object);
  frame.slot_40 = 0;
  if (value2->s32_70 != 0)
  {
    state = value2->s32_74;
    frame.slot_40 = 0;
    delta = 0;
    distance = 0;
    do
    {
      offset = 0;
      if (0 < state)
      {
        object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_70);
        while (1)
        {
          object_ptr = ((void *) object_ptr) + (offset * 0x20);
          if (delta == object_ptr->s32_10)
          {
            aux_ptr = (void *) gen_arru8_0048ce14;
            if (object_ptr->s32_c != 0)
            {
              aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, value2->voidptr_14)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_c))));
            }
            state = FUN_aae9_00331fd8(aux_ptr, value3);
            if ((state == 0) && (delta == 0))
            {
              frame.slot_40 = frame.slot_40 + 1;
              object->u32_0 = value2->u32_14;
              object->u32_4 = object_ptr->u32_14;
              object->u32_8 = object_ptr->u32_1c;
              state = value2->s32_14 + object_ptr->s32_20;
              if (object_ptr->s32_20 == 0)
              {
                state = 0;
              }
              object->u32_c = state;
              state = value2->s32_14 + object_ptr->s32_24;
              if (object_ptr->s32_24 == 0)
              {
                state = 0;
              }
              *((s32 *) ((((u8 *) object) + distance) + 0x10)) = state;
            }
            state = value2->s32_74;
          }
          offset = offset + 1;
          if (state <= offset)
            break;
          object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_70);
        }

      }
      delta = delta + 1;
      distance = distance + 0x14;
    }
    while (delta < 1);
  }
  return frame.slot_40;
}
