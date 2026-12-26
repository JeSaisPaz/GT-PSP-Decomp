/* GT PSP EBOOT 0x000b0178 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000b0178(Arg0Object_ab4935 *object, void *value2)
{
  u8 *object_bytes = (u8 *) object;
  Frame_000b0178 frame;
  u32 result;
  u32 state;
  u32 offset;
  FUN_000b0080(object, 1);
  FUN_003ad668(value2, &frame.slot_1c);
  if (frame.slot_1c != 0)
  {
    offset = 0;
    do
    {
      FUN_003ad694(value2, frame.slot_20);
      state = offset + 1;
      if ((offset < ((u32) object->s32_4)) && ((*((s8 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + offset)) = frame.slot_20[0], (-1) < frame.slot_20[0])))
      {
        object->s16_10 = (s16) state;
      }
      offset = state;
    }
    while (state < frame.slot_1c);
    if (frame.slot_1c != 0)
    {
      frame.slot_14 = frame.slot_1c;
      frame.slot_18 = 0;
      frame.slot_18 = FUN_e041_0036061c(((frame.slot_1c + 0x1f) >> 5) << 2);
      FUN_fix46ac88_000b6534(value2, frame.slot_18, ((frame.slot_14 + 0x1f) >> 5) << 2);
      if (((void *) (&object->ptr_8)) != (&frame.slot_18))
      {
        offset = ((object->s32_c + 0x1fU) >> 5) << 2;
        state = ((frame.slot_14 + 0x1f) >> 5) << 2;
        if (state <= offset)
        {
          offset = state;
        }
        FUN_8369_fix786752_00375a88(GT_LOAD_P(u32, object->ptr_8), frame.slot_18, offset);
      }
      if (frame.slot_18 != 0)
      {
        thunk_FUN_af41_0035dfc0(frame.slot_18);
      }
      frame.slot_18 = 0;
      frame.slot_14 = 0;
    }
  }
  result = FUN_23e6_003ad694(value2, object_bytes + 0x12);
  FUN_003ad6c0(result, object_bytes + 0x13);
  return;
}
