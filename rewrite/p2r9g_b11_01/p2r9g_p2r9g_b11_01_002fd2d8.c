/* GT PSP EBOOT 0x002fd2d8 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fd2d8(Arg0Object_e19320 *value, Arg1Object_62cabf *value2)
{
  Frame_002fd2d8 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  void *aux_ptr;
  s32 state;
  if ((-1) < value->s16_4)
  {
    aux_ptr = (void *) (GT_LOAD_P(void, value2->voidptr_60) + (value->s16_4 * 0x54));
    GT_STORE_P(frame.slot_48 , (void *) (&value2->s32_60));
    state = -1;
    frame.slot_38 = 0;
    frame.slot_34 = 0;
    frame.slot_4c = 0;
    if (aux_ptr != 0)
    {
      state = (s32) ((s16) (((s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) aux_ptr)) - value2->s32_60)) >> 2)))) * (-0x30c3)));
    }
    frame.slot_4e = 0xffff;
    aux_ptr = 0;
    frame.slot_50 = (u16) state;
    if ((-1) < state)
    {
      aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_1, frame.slot_48)->voidptr_0) + (state * 0x54);
    }
    frame.slot_30 = frame.slot_70;
    GT_STORE_P(frame.slot_24 , 0);
    GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_1, frame.slot_48));
    while (1)
    {
      GT_STORE_P(frame.slot_28 , (void *) aux_ptr);
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_2, frame.slot_28);
      if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_2, frame.slot_28) == 0)
        break;
      if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_2, frame.slot_28)->s8_51 == '\0')
      {
        FUN_00442cb0(&frame.slot_20, &frame.slot_50, &frame.slot_30);
        frame.slot_30 = frame.slot_20;
        GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(s32, frame.slot_1c));
        GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, frame.slot_18));
        GT_STORE_P(frame.slot_24 , (void *) GT_LOAD_P(void, frame.slot_14));
        FUN_002fd4bc(value2, aux_ptr);
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_2, frame.slot_28);
      }
      else
      {
        aux_ptr = 0;
        GT_STORE_P(frame.slot_24 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_2, frame.slot_28));
        if ((-1) < GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_2, frame.slot_28)->s16_52)
        {
          aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_1, frame.slot_2c)->voidptr_0) + (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fd2d8_2, frame.slot_28)->s16_52 * 0x54);
        }
      }
    }

    value->u16_4 = frame.slot_50;
  }
  return;
}
