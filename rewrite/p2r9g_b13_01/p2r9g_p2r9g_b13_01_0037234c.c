/* GT PSP EBOOT 0x0037234c - leaf helper */
#include "p2r9g_b13_01.h"
s32 p2r9g_p2r9g_b13_01_0037234c(Arg0Object_26ab4f *object, Arg1Object_31e67e *object2)
{
  Frame_0037234c frame;
  s32 *aux_ptr;
  s32 offset;
  u32 word;
  u32 state;
  u32 status;
  s32 mode;
  void *temp_ptr;
  s32 delta;
  delta = 0;
  if (object2->s32_0 != 0)
  {
    mode = 0;
    status = 0;
    temp_ptr = 0;
    do
    {
      if (object2->s32_4 == 0)
      {
        offset = object2->s32_0;
      }
      else
      {
        offset = ((s32) ((__INTPTR_TYPE__) object2)) + (4 - object2->s32_4);
        state = status & 0xff;
        if (mode != offset)
        {
          status = FUN_00371f68(offset);
          state = status & 0xff;
          temp_ptr = (void *) FUN_00371edc(state, object);
          word = object->u32_10;
          mode = offset;
          if ((word & 0x7f8) == 0x7f8)
          {
            object->u32_10 = (word & 0xfffff807) | (state << 3);
          }
          else
            if (status != ((word & 0x7ff) >> 3))
          {
            object->u32_10 = word | 4;
          }
        }
        FUN_e378_00371da0(state, temp_ptr, ((void *) object2) + 8, frame.slot_40);
        state = FUN_00371c8c(state);
        word = 0xffffffff;
        if (state < 4)
        {
          word = (1 << ((state & 3) << 3)) - 1;
        }
        if ((word & frame.slot_40[0]) == 0)
        {
          offset = object2->s32_0;
        }
        else
        {
          delta = delta + 1;
          if (frame.slot_40[0] < object->u32_0)
          {
            object->u32_0 = frame.slot_40[0];
          }
          offset = object2->s32_0;
        }
      }
      aux_ptr = (s32 *) ((((u8 *) object2) + offset) + 4);
      object2 = (Arg1Object_31e67e *) ((((u8 *) object2) + offset) + 4);
    }
    while ((*aux_ptr) != 0);
  }
  return delta;
}
