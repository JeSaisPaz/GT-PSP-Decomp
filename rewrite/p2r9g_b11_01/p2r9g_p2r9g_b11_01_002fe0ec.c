/* GT PSP EBOOT 0x002fe0ec - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fe0ec(Arg0Object_28606e *value)
{
  Frame_002fe0ec frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  LocalView_p2r9g_b11_01_002fe0ec_tmp *object_ptr;
  s16 word;
  GT_STORE_P(frame.slot_38 , 0);
  if ((-1) < value->s16_98)
  {
    GT_STORE_P(frame.slot_38 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fe0ec_1, value->ptr_a0)->voidptr_0) + (value->s16_98 * 6)));
  }
  GT_STORE_P(frame.slot_3c , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fe0ec_1, value->ptr_a0));
  frame.slot_40 = frame.slot_50;
  GT_STORE_P(frame.slot_34 , 0);
  while (1)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe0ec_tmp, frame.slot_38);
    if (GT_LOAD_P(LocalView_p2r9g_b11_01_002fe0ec_tmp, frame.slot_38) == 0)
      break;
    if ((((s32) (((u32) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe0ec_tmp, frame.slot_38)->u16_2) << 0x11)) < 0) && ((-1) < ((s16) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe0ec_tmp, frame.slot_38)->u16_2)))
    {
      GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe0ec_tmp, frame.slot_38));
      if (GT_LOAD_P(LocalView_p2r9g_b11_01_002fe0ec_tmp, frame.slot_38)->s16_4 < 0)
      {
        GT_STORE_P(frame.slot_38 , 0);
      }
      else
      {
        GT_STORE_P(frame.slot_38 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fe0ec_1, frame.slot_3c)->voidptr_0) + (GT_LOAD_P(LocalView_p2r9g_b11_01_002fe0ec_tmp, frame.slot_38)->s16_4 * 6)));
      }
    }
    else
    {
      FUN_00443dfc(&frame.slot_30, &value->s16_98, &frame.slot_40);
      frame.slot_40 = frame.slot_30;
      GT_STORE_P(frame.slot_3c , (void *) GT_LOAD_P(s32, frame.slot_2c));
      GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, frame.slot_28));
      GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(void, frame.slot_24));
      object_ptr->u16_4 = value->u16_88;
      word = ((s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fe0ec_1, value->ptr_90)->u32_0)) >> 1)))) * (-0x5555);
      if (value->s16_88 == (-1))
      {
        value->s16_8a = word;
      }
      value->s16_88 = word;
      value->s32_8c = value->s32_8c + 1;
    }
  }

  return;
}
