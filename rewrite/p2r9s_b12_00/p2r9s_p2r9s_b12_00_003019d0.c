/* GT PSP EBOOT 0x003019d0 - leaf helper */
#include "p2r9s_b12_00.h"
void p2r9s_p2r9s_b12_00_003019d0(Arg0Object_dc4913 *value, s32 *object2, Arg2Object_3e36fd *object3)
{
  Frame_003019d0 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  u8 data_word = 0; /* original spills unwritten v0 low byte and unwritten stack bytes; 0 matches the allowed deterministic choice. */
  s16 state;
  float value_f;
  word = 1;
  frame.slot_40 = (((u32) (((u32) GenLoadLE(&frame.slot_40, 1, 3)) & 16777215)) << 8) | (((u32) data_word) & 255);
  GT_STORE_P(frame.slot_18 , (LocalView_p2r9s_b12_00_NestedView_003019d0_1 *) ((__INTPTR_TYPE__) ((*object2) + (object3->s16_0 * 0xf0))));
  frame.slot_20 = frame.slot_40;
  GT_STORE_P(frame.slot_14 , 0);
  GT_STORE_P(frame.slot_1c , (void *) object2);
  while (GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18) != 0)
  {
    value_f = (float) thunk_FUN_003b7e94((LocalView_p2r9s_b12_00_NestedView_003019d0_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)) + 0x38), (LocalView_p2r9s_b12_00_NestedView_003019d0_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)) + 0x38));
    if ((value->f32_44 <= value_f) || ((value_f = (float) thunk_FUN_003b7e94((LocalView_p2r9s_b12_00_NestedView_003019d0_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)) + 0x50), (LocalView_p2r9s_b12_00_NestedView_003019d0_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)) + 0x50)), value->f32_48 <= value_f)))
    {
      word = 0;
      GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)->u16_e2 = GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)->u16_e2 & 0xfffb;
    }
    else
    {
      GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)->u16_e2 = GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18)->u16_e2 | 4;
    }
    GT_STORE_P(frame.slot_14 , (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18));
    state = FUN_00442d74(GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_1, frame.slot_18), &frame.slot_20, value);
    GT_STORE_P(frame.slot_18 , 0);
    if ((-1) < state)
    {
      GT_STORE_P(frame.slot_18 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_003019d0_2, frame.slot_1c)->voidptr_0) + (state * 0xf0)));
    }
  }

  if (word)
  {
    object3->u16_2 = object3->u16_2 | 0x4000;
  }
  return;
}
