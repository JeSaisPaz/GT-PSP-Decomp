/* GT PSP EBOOT 0x002cf37c - leaf helper */
#include "p2r4_b11_00.h"
s32 gen_p2r4_b11_00_002cf37c(Arg0Object_c58012 *object, void *value2)
{
  s8 state;
  LocalView_p2r4_b11_00_002cf37c_tmp *object_ptr;
  s32 offset;
  s32 delta;
  s8 *aux_ptr;
  object_ptr = FUN_002cf310(object, value2);
  offset = 0;
  if (object_ptr == 0)
  {
    offset = 0;
    if (0 < object->s32_4)
    {
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      offset = 0;
      if (object_ptr->s8_10 != '\0')
      {
        aux_ptr = ((void *) object_ptr) + 0x30;
        delta = 0;
        do
        {
          object_ptr = ((void *) object_ptr) + 0x20;
          delta = delta + 1;
          offset = delta * 0x20;
          if (object->s32_4 == delta)
          {
            return 0;
          }
          state = *aux_ptr;
          aux_ptr = (void *) (((u8 *) aux_ptr) + 0x20);
        }
        while (state != '\0');
      }
      FUN_440f_00378830(&object_ptr->s8_10, value2, 0xf);
      *((((u8 *) GT_LOAD_P(void, object->voidptr_0)) + offset) + 0x1f) = 0;
      offset = offset + object->s32_0;
    }
  }
  return offset;
}
