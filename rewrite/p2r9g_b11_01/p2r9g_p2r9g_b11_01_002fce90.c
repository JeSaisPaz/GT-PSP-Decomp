/* GT PSP EBOOT 0x002fce90 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fce90(Arg0Object_18ff4d *value, Arg1Object_6b5930 *object2)
{
  Frame_002fce90 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u16 *aux_ptr;
  s32 offset;
  s32 state;
  if ((-1) < value->s16_ec)
  {
    GT_STORE_P(frame.slot_48 , (void *) (&object2->s32_44));
    offset = object2->s32_44 + (value->s16_ec * 8);
    state = -1;
    frame.slot_38 = 0;
    frame.slot_34 = 0;
    frame.slot_4c = 0;
    if (offset != 0)
    {
      state = (s32) ((s16) ((offset - object2->s32_44) >> 3));
    }
    frame.slot_4e = 0xffff;
    GT_STORE_P(frame.slot_28 , 0);
    frame.slot_50 = (u16) state;
    if ((-1) < state)
    {
      GT_STORE_P(frame.slot_28 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_48)->voidptr_0) + (state * 8)));
    }
    frame.slot_30 = frame.slot_70;
    GT_STORE_P(frame.slot_24 , 0);
    GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_48));
    label_1:
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_28);

    if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_28) != 0)
    {
      if ((GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_28)->u16_0 & 1) == 0)
      {
        if ((((*((u16 *) ((((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + ((GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_28)->s16_2 * 0xf0))) + 0xe2))) & value->u16_e2) & 4) == 0)
        {
          FUN_00442854(&frame.slot_20, &frame.slot_50, &frame.slot_30);
          frame.slot_30 = frame.slot_20;
          GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(s32, frame.slot_1c));
          GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(u16, frame.slot_18));
          GT_STORE_P(frame.slot_24 , (void *) GT_LOAD_P(u16, frame.slot_14));
          FUN_002fd6f4(object2, aux_ptr);
          goto label_1;
        }
      }
      GT_STORE_P(frame.slot_24 , (void *) aux_ptr);
      if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_28)->s16_6 < 0)
      {
        GT_STORE_P(frame.slot_28 , 0);
      }
      else
      {
        GT_STORE_P(frame.slot_28 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_2c)->voidptr_0) + (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fce90_1, frame.slot_28)->s16_6 * 8)));
      }
      goto label_1;
    }
    value->u16_ec = frame.slot_50;
  }
  return;
}
