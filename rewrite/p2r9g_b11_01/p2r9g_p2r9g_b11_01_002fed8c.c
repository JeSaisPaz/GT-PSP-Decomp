/* GT PSP EBOOT 0x002fed8c - leaf helper */
#include "p2r9g_b11_01.h"
Arg1Object_3e36fd *p2r9g_p2r9g_b11_01_002fed8c(Arg0Object_bd8917 *object, Arg1Object_3e36fd *object2, Arg2Object_80885a *object3)
{
  Frame_002fed8c frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u16 word;
  s16 state;
  s32 offset;
  word = object3->u16_2;
  object2->u16_2 = (object2->u16_2 & 0xc000U) | ((((s16) (((s32) (((u32) ((u16) object2->u16_2)) << 0x12)) >> 0x12)) + ((s16) (((s32) (((u32) word) << 0x12)) >> 0x12))) & 0x3fffU);
  offset = object->s32_7c;
  frame.slot_50 = (((u32) (((u32) GenLoadLE(&frame.slot_50, 1, 3)) & 16777215)) << 8) | (((u32) ((s8) (((s32) (((u32) word) << 0x12)) >> 0x12))) & 255);
  GT_STORE_P(frame.slot_48 , (void *) (GT_LOAD_P(void, object->voidptr_0) + (object3->u16_0 * 0xf0)));
  frame.slot_30 = frame.slot_50;
  frame.slot_44 = 0;
  frame.slot_40 = frame.slot_50;
  frame.slot_34 = 0;
  GT_STORE_P(frame.slot_24 , 0);
  GT_STORE_P(frame.slot_4c , (void *) object);
  GT_STORE_P(frame.slot_3c , (void *) object);
  GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, frame.slot_48));
  GT_STORE_P(frame.slot_2c , (void *) object);
  GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, frame.slot_48));
  while (GT_LOAD_P(Arg0Object_bd8917, frame.slot_28) != 0)
  {
    GT_LOAD_P(Arg0Object_bd8917, frame.slot_28)->s16_ea = ((s16) ((((s32) ((__INTPTR_TYPE__) object2)) - offset) >> 1)) * (-0x5555);
    GT_STORE_P(frame.slot_24 , (void *) GT_LOAD_P(Arg0Object_bd8917, frame.slot_28));
    state = FUN_00442d74(GT_LOAD_P(Arg0Object_bd8917, frame.slot_28), &frame.slot_30, object);
    GT_STORE_P(frame.slot_28 , 0);
    if ((-1) < state)
    {
      GT_STORE_P(frame.slot_28 , (void *) (GT_LOAD_P(void, GT_LOAD_P(Arg0Object_bd8917, frame.slot_2c)->voidptr_0) + (state * 0xf0)));
    }
  }

  frame.slot_70 = (((u32) (((u32) GenLoadLE(&frame.slot_70, 1, 3)) & 16777215)) << 8) | (((u32) ((s8) ((__INTPTR_TYPE__) object))) & 255);
  frame.slot_80 = (((u32) (((u32) GenLoadLE(&frame.slot_80, 1, 3)) & 16777215)) << 8) | (((u32) ((s8) ((__INTPTR_TYPE__) object))) & 255);
  frame.slot_98 = object->s32_0 + (object3->u16_0 * 0xf0);
  frame.slot_88 = object->s32_0 + (object2->s16_0 * 0xf0);
  frame.slot_a0 = frame.slot_80;
  frame.slot_90 = frame.slot_70;
  frame.slot_64 = 0;
  frame.slot_60 = frame.slot_70;
  frame.slot_54 = 0;
  frame.slot_84 = 0;
  frame.slot_74 = 0;
  frame.slot_94 = 0;
  GT_STORE_P(frame.slot_9c , (void *) object);
  GT_STORE_P(frame.slot_8c , (void *) object);
  GT_STORE_P(frame.slot_7c , (void *) object);
  frame.slot_78 = frame.slot_98;
  GT_STORE_P(frame.slot_6c , (void *) object);
  frame.slot_68 = frame.slot_88;
  GT_STORE_P(frame.slot_5c , (void *) object);
  frame.slot_58 = frame.slot_88;
  FUN_00444ec4(&frame.slot_90, &frame.slot_a0, &frame.slot_30);
  object2->s16_0 = object3->u16_0;
  object3->u16_2 = object3->u16_2 | 0x8000;
  return object2;
}
