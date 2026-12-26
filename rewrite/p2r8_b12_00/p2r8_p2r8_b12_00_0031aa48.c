/* GT PSP EBOOT 0x0031aa48 - leaf helper */
#include "p2r8_b12_00.h"
u32 p2r8_p2r8_b12_00_0031aa48(Arg0Object_014e25 *object, s8 *object2)
{
  Frame_0031aa48 frame;
  s8 state;
  s32 offset;
  s32 delta;
  if (object2 != 0)
  {
    offset = object->s32_0;
    if (offset == 0)
    {
      return 0;
    }
    state = *object2;
    GT_STORE_P(frame.slot_2c , (void *) object2);
    while (state != '\0')
    {
      GT_STORE_P(frame.slot_2c , (LocalView_p2r8_b12_00_NestedView_0031aa48_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b12_00_NestedView_0031aa48_1, frame.slot_2c)) + 4));
      state = GT_LOAD_P(LocalView_p2r8_b12_00_NestedView_0031aa48_1, frame.slot_2c)->u32_0;
    }

    frame.slot_28 = object->s32_4;
    GT_STORE_P(frame.slot_24 , GT_LOAD_P(void, object->voidptr_8));
    GT_STORE_P(frame.slot_30 , object2);
    GT_STORE_P(frame.slot_1c , object2);
    if (frame.slot_28 < 1)
      goto label_1;
    offset = 0;
    do
    {
      delta = offset * 8;
      offset = offset + 1;
      *((u32 *) (delta + GT_LOAD_P(void, frame.slot_24))) = 0xffffffff;
      *((u32 *) ((delta + GT_LOAD_P(void, frame.slot_24)) + 4)) = 0xffffffff;
    }
    while (offset < frame.slot_28);
    do
    {
      offset = object->s32_0;
      label_1:
      GT_STORE_P(frame.slot_20 , GT_LOAD_P(s8, frame.slot_1c));

      offset = FUN_00333954(gt_ptr_from_u32(offset), &frame.slot_30);
      if (offset != 0)
      {
        return 1;
      }
      if (((void *) GT_LOAD_P(s8, frame.slot_20)) == GT_LOAD_P(LocalView_p2r8_b12_00_NestedView_0031aa48_1, frame.slot_2c))
      {
        return 0;
      }
      FUN_00316c1c(&frame.slot_20);
      GT_STORE_P(frame.slot_1c , GT_LOAD_P(s8, frame.slot_20));
    }
    while (((void *) GT_LOAD_P(s8, frame.slot_20)) != GT_LOAD_P(LocalView_p2r8_b12_00_NestedView_0031aa48_1, frame.slot_2c));
  }
  return 0;
}
